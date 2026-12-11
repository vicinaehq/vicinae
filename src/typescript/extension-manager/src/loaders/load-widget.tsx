import { AsyncLocalStorage } from "node:async_hooks";
import { pathToFileURL } from "node:url";
import { showToast, Toast } from "@vicinae/api";
import * as React from "react";
import { type ComponentType, Suspense } from "react";
import { type CallbackHandler, callbackManager } from "../callback";
import { globalState } from "../globals";
import type * as extensionServer from "../proto/extension-manager";
import { createRenderer, type RenderBatch } from "../reconciler";

const ACTION_TIME_LIMIT_MS = 30_000;

class WidgetError extends Error {
	override name = "WidgetError";
}

// feedback or setup UI asked for outside an action: the call fails, the widget keeps running
class NotInteractiveError extends Error {
	override name = "NotInteractiveError";

	constructor(
		readonly api: string,
		message: string,
	) {
		super(message);
	}
}

// thrown outside of any promise chain so that it stops the worker instead of being caught by the caller
const stopWidget = (message: string) => {
	setImmediate(() => {
		throw new WidgetError(message);
	});
};

/**
 * One run of an action. Its time limit is paused while it waits on the user, in an alert or a sign-in.
 */
class ActionRun {
	private timer?: NodeJS.Timeout;
	private remaining = ACTION_TIME_LIMIT_MS;
	private startedAt = 0;
	private waiting = 0;
	private done = false;

	// an action that opens an alert before its first await is already waiting when it starts
	start() {
		if (this.waiting === 0) this.resume();
	}

	finish() {
		this.done = true;
		clearTimeout(this.timer);
	}

	async exclude<T>(task: Promise<T>): Promise<T> {
		if (this.waiting++ === 0) this.pause();
		try {
			return await task;
		} finally {
			if (--this.waiting === 0) this.resume();
		}
	}

	private pause() {
		if (!this.timer) return;
		clearTimeout(this.timer);
		this.timer = undefined;
		this.remaining -= Date.now() - this.startedAt;
	}

	private resume() {
		if (this.done) return;
		clearTimeout(this.timer);
		this.startedAt = Date.now();
		this.timer = setTimeout(
			() => stopWidget("Widget action timed out."),
			Math.max(0, this.remaining),
		);
	}
}

const actionScope = new AsyncLocalStorage<ActionRun>();

const showActionError = (error: unknown) => {
	const message = error instanceof Error ? error.message : String(error);
	showToast({
		style: Toast.Style.Failure,
		title: "Action failed",
		message,
	}).catch(() => {});
};

const runAction = (handler: CallbackHandler, args: any[]) => {
	const run = new ActionRun();

	actionScope.run(run, () => {
		let result: unknown;

		try {
			result = (handler as (...a: any[]) => unknown)(...args);
		} catch (error) {
			run.finish();
			showActionError(error);
			return;
		}

		if (!(result instanceof Promise)) {
			run.finish();
			return;
		}

		run.start();
		result.then(
			() => run.finish(),
			(error) => {
				run.finish();
				showActionError(error);
			},
		);
	});
};

const NavigationContext = React.createContext({
	push: (_node: React.ReactNode) => {
		stopWidget(
			"Widgets can't show a view. Use launchCommand to open a command instead.",
		);
	},
	pop: () => {},
});

class ErrorBoundary extends React.Component<
	{ children: React.ReactNode },
	{ error?: Error }
> {
	state: { error?: Error } = {};

	componentDidCatch(error: Error) {
		this.setState({ error });
	}

	render() {
		if (this.state.error) throw this.state.error;
		return this.props.children;
	}
}

export default async function (data: extensionServer.LaunchEventData) {
	const extension = data.extension_title || data.extension_name;

	globalState.navigationContext = NavigationContext;
	globalState.interaction = {
		assertInteractive(api = "This API") {
			if (actionScope.getStore()) return;
			throw new NotInteractiveError(
				api,
				`${extension} cannot open feedback or setup UI automatically. Invoke it from a widget action, or launch a normal command to complete setup.`,
			);
		},
		excludeFromActionTime<T>(task: Promise<T>) {
			return actionScope.getStore()?.exclude(task) ?? task;
		},
		assertAvailable(api: string) {
			throw new Error(`${api} isn't available in widgets.`);
		},
	};
	callbackManager.setRunner(runAction);

	// a widget that shows a toast while it loads, without awaiting it, would otherwise stop
	process.on("unhandledRejection", (reason) => {
		if (!(reason instanceof NotInteractiveError)) throw reason;
		console.warn(
			`${reason.api} was called outside a widget action and did nothing: ${reason.message}`,
		);
	});

	const module = await import(pathToFileURL(data.entrypoint).href);
	const Component: ComponentType = module.default.default;

	if (typeof Component !== "function") {
		throw new Error("Missing widget entry point");
	}

	const sendRender = (batch: RenderBatch) => {
		globalState.client.UI.render(JSON.stringify(batch));
	};
	const renderer = createRenderer({
		onInitialRender: sendRender,
		onUpdate: sendRender,
	});
	globalState.renderer = renderer;

	renderer.render(
		<view>
			<ErrorBoundary>
				<Suspense fallback={null}>
					<Component />
				</Suspense>
			</ErrorBoundary>
		</view>,
	);
}
