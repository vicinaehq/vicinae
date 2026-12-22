import React, { type ReactNode } from "react";
import { Action } from "./actions";
import { ActionPanel } from "./action-pannel";

export type DeclarativeActionType =
	"open-url" | "open-path" | "copy-text" | "paste-text" | "reveal-path";

export interface SerializedPrimaryAction {
	type: DeclarativeActionType;
	target: string;
	title?: string;
	app?: string;
	concealed?: boolean;
}

export const LAZY_PROP_SYMBOL = Symbol.for("vicinae.lazyProp");

export interface LazyPrimaryActionProp {
	readonly [LAZY_PROP_SYMBOL]: () => SerializedPrimaryAction | undefined;
}

export type PrimaryActionProp =
	SerializedPrimaryAction | LazyPrimaryActionProp | undefined;

export interface ExtractPrimaryActionOptions {
	/**
	 * When true, pure stateless wrapper components (e.g. `<Actions item={item} />`)
	 * are invoked inside a try/catch to inspect the ActionPanel they return.
	 * MUST only be enabled outside React's render phase so any hook call inside a
	 * stateful component throws cleanly instead of attaching to the host fiber.
	 */
	unwrapComponents?: boolean;
}

type Candidate =
	{ kind: "declarative"; action: SerializedPrimaryAction } | { kind: "opaque" };

const MAX_DEPTH = 16;

const NON_UNWRAPPABLE_BUILTINS = new Set<unknown>([
	Action,
	Action.OpenInBrowser,
	Action.Open,
	Action.CopyToClipboard,
	Action.Paste,
	Action.ShowInFinder,
	Action.OpenWith,
	Action.Push,
	Action.SubmitForm,
	Action.Trash,
	Action.RunInTerminal,
	Action.CreateQuicklink,
	Action.PickDate,
	Action.ToggleQuickLook,
	Action.CreateSnippet,
	ActionPanel,
	ActionPanel.Section,
	ActionPanel.Submenu,
]);

const REACT_MEMO_TYPE = Symbol.for("react.memo");
const REACT_FORWARD_REF_TYPE = Symbol.for("react.forward_ref");

function getUnwrappableComponent(
	type: unknown,
): ((props: Record<string, unknown>) => unknown) | undefined {
	if (NON_UNWRAPPABLE_BUILTINS.has(type)) return undefined;

	if (typeof type === "function") {
		if (type.prototype?.isReactComponent) return undefined;
		return type as (props: Record<string, unknown>) => unknown;
	}

	if (type != null && typeof type === "object") {
		const obj = type as Record<string, unknown>;
		if (obj.$$typeof === REACT_MEMO_TYPE) {
			return getUnwrappableComponent(obj.type);
		}
		if (
			obj.$$typeof === REACT_FORWARD_REF_TYPE &&
			typeof obj.render === "function"
		) {
			const render = obj.render as (
				props: Record<string, unknown>,
				ref: unknown,
			) => unknown;
			return (props) => render(props, null);
		}
	}

	return undefined;
}

function isNonEmptyString(value: unknown): value is string {
	return typeof value === "string" && value.length > 0;
}

function titleProp(props: Record<string, unknown>): { title?: string } {
	return isNonEmptyString(props.title) ? { title: props.title } : {};
}

function hasCallback(props: Record<string, unknown>, key: string): boolean {
	return props[key] != null;
}

function extractApp(value: unknown): string | undefined {
	if (isNonEmptyString(value)) return value;
	if (value != null && typeof value === "object") {
		const record = value as Record<string, unknown>;
		for (const key of ["id", "path", "name"] as const) {
			if (isNonEmptyString(record[key])) return record[key];
		}
	}
	return undefined;
}

function stringOrNumberContent(
	props: Record<string, unknown>,
): string | undefined {
	const content = props.content;
	if (typeof content !== "string" && typeof content !== "number") {
		return undefined;
	}
	const target = String(content);
	return target.length > 0 ? target : undefined;
}

function declarativeCandidate(
	type: unknown,
	props: Record<string, unknown>,
): Candidate {
	const opaque: Candidate = { kind: "opaque" };

	if (type === Action.OpenInBrowser) {
		if (
			!hasCallback(props, "onOpen") &&
			!hasCallback(props, "onAction") &&
			isNonEmptyString(props.url)
		) {
			return {
				kind: "declarative",
				action: { type: "open-url", target: props.url, ...titleProp(props) },
			};
		}
		return opaque;
	}

	if (type === Action.Open) {
		if (
			!hasCallback(props, "onOpen") &&
			!hasCallback(props, "onAction") &&
			isNonEmptyString(props.target)
		) {
			const app = extractApp(props.app) ?? extractApp(props.application);
			return {
				kind: "declarative",
				action: {
					type: "open-path",
					target: props.target,
					...titleProp(props),
					...(app ? { app } : {}),
				},
			};
		}
		return opaque;
	}

	if (type === Action.CopyToClipboard) {
		const target = stringOrNumberContent(props);
		if (
			target !== undefined &&
			!hasCallback(props, "onCopy") &&
			!hasCallback(props, "onAction")
		) {
			return {
				kind: "declarative",
				action: {
					type: "copy-text",
					target,
					...titleProp(props),
					...(props.concealed ? { concealed: true } : {}),
				},
			};
		}
		return opaque;
	}

	if (type === Action.Paste) {
		const target = stringOrNumberContent(props);
		if (
			target !== undefined &&
			!hasCallback(props, "onPaste") &&
			!hasCallback(props, "onAction")
		) {
			return {
				kind: "declarative",
				action: {
					type: "paste-text",
					target,
					...titleProp(props),
				},
			};
		}
		return opaque;
	}

	if (type === Action.ShowInFinder) {
		if (
			!hasCallback(props, "onShow") &&
			!hasCallback(props, "onAction") &&
			props.path != null &&
			String(props.path).length > 0
		) {
			return {
				kind: "declarative",
				action: {
					type: "reveal-path",
					target: String(props.path),
					...titleProp(props),
				},
			};
		}
		return opaque;
	}

	return opaque;
}

interface WalkResult {
	action: SerializedPrimaryAction | undefined;
	sawUnwrappable: boolean;
}

function walkActions(
	actions: ReactNode,
	unwrapComponents: boolean,
): WalkResult {
	let firstCandidate: Candidate | undefined;
	let autoFocusCandidate: Candidate | undefined;
	let sawUnwrappable = false;

	const record = (
		candidate: Candidate,
		props: Record<string, unknown> | undefined,
	) => {
		if (firstCandidate === undefined) firstCandidate = candidate;
		if (autoFocusCandidate === undefined && props?.autoFocus === true) {
			autoFocusCandidate = candidate;
		}
	};

	const walk = (node: unknown, depth: number): void => {
		if (node == null || typeof node === "boolean") return;
		if (typeof node === "string" || typeof node === "number") return;

		if (depth > MAX_DEPTH) {
			record({ kind: "opaque" }, undefined);
			return;
		}

		if (Array.isArray(node)) {
			for (const child of node) walk(child, depth + 1);
			return;
		}

		if (React.isValidElement(node)) {
			const props = (node.props ?? {}) as Record<string, unknown>;
			const type: unknown = node.type;

			if (
				type === React.Fragment ||
				type === ActionPanel ||
				type === ActionPanel.Section
			) {
				walk(props.children, depth + 1);
				return;
			}

			if (type === ActionPanel.Submenu || type === Action.OpenWith) {
				record({ kind: "opaque" }, props);
				return;
			}

			const unwrappable = getUnwrappableComponent(type);
			if (unwrappable) {
				if (unwrapComponents) {
					try {
						const rendered = unwrappable(props);
						if (
							rendered != null &&
							typeof rendered === "object" &&
							typeof (rendered as PromiseLike<unknown>).then === "function"
						) {
							record({ kind: "opaque" }, props);
							return;
						}
						walk(rendered, depth + 1);
					} catch {
						record({ kind: "opaque" }, props);
					}
					return;
				}
				sawUnwrappable = true;
			}

			// Declarative candidates, known dynamic actions, and non-unwrapped
			// components all become candidates here.
			record(declarativeCandidate(type, props), props);
			return;
		}

		if (typeof node === "object" && Symbol.iterator in node && node !== null) {
			for (const child of node as Iterable<unknown>) {
				walk(child, depth + 1);
			}
			return;
		}

		record({ kind: "opaque" }, undefined);
	};

	walk(actions, 0);

	const winner = autoFocusCandidate ?? firstCandidate;
	return {
		action: winner?.kind === "declarative" ? winner.action : undefined,
		sawUnwrappable,
	};
}

/**
 * Statically extracts the action Enter would trigger for a panel, without
 * mounting any component. Only provably declarative actions are returned;
 * anything that cannot be proven declarative is treated as an opaque
 * candidate, so an earlier dynamic action is never skipped in favour of a
 * later declarative one. The winner is the first `autoFocus` candidate if
 * any, otherwise the first candidate.
 */
export function extractPrimaryDeclarativeAction(
	actions: ReactNode,
	options?: ExtractPrimaryActionOptions,
): SerializedPrimaryAction | undefined {
	return walkActions(actions, options?.unwrapComponents === true).action;
}

/**
 * Resolves `primaryAction` for `<list-item>` / `<grid-item>`. Inline panels
 * resolve immediately; when an unwrappable custom wrapper component is present
 * (e.g. `<Actions item={item} />`), returns a lazy prop marker that the
 * reconciler evaluates outside React's render phase before serializing the
 * batch.
 */
export function resolvePrimaryActionProp(
	actions: ReactNode,
): PrimaryActionProp {
	const result = walkActions(actions, false);
	if (!result.sawUnwrappable) return result.action;
	return {
		[LAZY_PROP_SYMBOL]: () => walkActions(actions, true).action,
	};
}
