import Reconciler, { type OpaqueRoot } from "react-reconciler";
import { setTimeout, clearTimeout } from "node:timers";
import { DefaultEventPriority } from "react-reconciler/constants";
import React, { type ReactElement } from "react";
import { callbackManager } from "./callback";

type InstanceType = string;
type InstanceProps = Record<string, any>;

type Instance = {
	id: number;
	props: Record<string, any>;
	lazyProps?: Map<string, () => unknown>;
	parent?: Instance;
	children: Instance[];
	handlers: Map<string, string>;
	dirtyGen: number;
	// false while React is still building the subtree the node belongs to
	attached: boolean;
	propsPending: boolean;
	childrenPending: boolean;
	lazyPending: boolean;
};
type Container = Instance;

type TextInstance = Instance;
type SuspenseInstance = any;
type HydratableInstance = any;
type PublicInstance = Instance;
type HostContext = {};
type UpdatePayload = any[];
type ChildSet = {};
type MyTimeoutHandle = number;
type NoTimeout = number;

/**
 * What changed since the previous batch, to apply to the copy of the tree kept on the native side.
 * A changed node comes with all its props, a changed parent with its whole list of children,
 * and a removed subtree with its root only.
 */
export type RenderBatch = {
	nodes: [id: number, props: Record<string, any>][];
	children: [id: number, children: number[]][];
	removed: number[];
	views: { root: number; dirty: boolean }[];
};

const ctx: HostContext = {};
const TEXT_TAG = "#text";
const ROOT_ID = 0;
const LAZY_PROP_SYMBOL = Symbol.for("vicinae.lazyProp");

function isLazyProp(
	value: unknown,
): value is { readonly [LAZY_PROP_SYMBOL]: () => unknown } {
	return (
		value != null &&
		typeof value === "object" &&
		typeof (value as Record<symbol, unknown>)[LAZY_PROP_SYMBOL] === "function"
	);
}
let frameGen = 0;
let nextNodeId = ROOT_ID + 1;

const pending = {
	nodes: [] as Instance[],
	children: [] as Instance[],
	lazyNodes: [] as Instance[],
	removed: [] as number[],
};

const createNode = (id: number, type: string): Instance => ({
	id,
	props: { $t: type },
	parent: undefined,
	children: [],
	handlers: new Map(),
	dirtyGen: -1,
	attached: false,
	propsPending: false,
	childrenPending: false,
	lazyPending: false,
});

// never sent: only kept so that React can position other nodes relative to them
const isText = (node: Instance): boolean => node.props.$t === TEXT_TAG;

const releaseHandler = (instance: Instance, prop: string) => {
	const id = instance.handlers.get(prop);
	if (!id) return;

	callbackManager.deferRemoval(id);
	instance.handlers.delete(prop);
};

const isPlain = (proto: unknown) =>
	proto === Object.prototype || proto === null;

/**
 * Whether two prop values serialize to the same thing. Components rebuild objects such as
 * icons and accessories on every render, so identity alone would flag every node as changed.
 * Anything that is not a plain object or array is only ever equal to itself.
 */
const isWireEqual = (a: unknown, b: unknown): boolean => {
	if (a === b) return true;
	if (typeof a !== "object" || typeof b !== "object" || !a || !b) return false;

	if (Array.isArray(a)) {
		if (!Array.isArray(b) || a.length !== b.length) return false;
		return a.every((value, idx) => isWireEqual(value, b[idx]));
	}

	if (!isPlain(Object.getPrototypeOf(a)) || !isPlain(Object.getPrototypeOf(b)))
		return false;

	const keys = Object.keys(a);
	if (keys.length !== Object.keys(b).length) return false;

	return keys.every(
		(key) =>
			key in b &&
			isWireEqual(
				(a as Record<string, unknown>)[key],
				(b as Record<string, unknown>)[key],
			),
	);
};

const emitDirty = (instance?: Instance) => {
	let current = instance;
	while (current) {
		if (current.dirtyGen === frameGen) break;
		current.dirtyGen = frameGen;
		current = current.parent;
	}
};

const queueProps = (instance: Instance) => {
	if (instance.propsPending) return;
	instance.propsPending = true;
	pending.nodes.push(instance);
};

const queueChildren = (instance: Instance) => {
	if (instance.childrenPending) return;
	instance.childrenPending = true;
	pending.children.push(instance);
};

const queueLazy = (instance: Instance) => {
	if (instance.lazyPending) return;
	instance.lazyPending = true;
	pending.lazyNodes.push(instance);
};

const attach = (instance: Instance) => {
	if (isText(instance)) return;

	instance.attached = true;
	if (instance.lazyProps && instance.lazyProps.size > 0) queueLazy(instance);
	queueProps(instance);
	if (instance.children.length > 0) queueChildren(instance);
	for (const child of instance.children) attach(child);
};

const detach = (instance: Instance) => {
	instance.attached = false;
	for (const handler of instance.handlers.values())
		callbackManager.deferRemoval(handler);
	for (const child of instance.children) detach(child);
};

const place = (parent: Instance, child: Instance, before?: Instance) => {
	// React also calls this to move a child it already placed
	const current = parent.children.indexOf(child);
	if (current !== -1) parent.children.splice(current, 1);

	if (before) {
		const idx = parent.children.indexOf(before);
		if (idx === -1) throw new Error("Unreachable");
		parent.children.splice(idx, 0, child);
	} else {
		parent.children.push(child);
	}

	child.parent = parent;

	// a parent that is not attached yet is sent whole once it is
	if (!parent.attached || isText(child)) return;

	if (!child.attached) attach(child);
	queueChildren(parent);
	emitDirty(child);
};

const unplace = (parent: Instance, child: Instance) => {
	const idx = parent.children.indexOf(child);
	if (idx === -1) return;

	parent.children.splice(idx, 1);
	child.parent = undefined;

	const wasAttached = child.attached;
	detach(child);

	if (!wasAttached) return;

	pending.removed.push(child.id);
	queueChildren(parent);
	emitDirty(parent);
};

function traceWrap(hostConfig: any) {
	let traceWrappedHostConfig = {} as any;
	Object.keys(hostConfig).map((key) => {
		const func = hostConfig[key];
		traceWrappedHostConfig[key] = (...args: any[]) => {
			console.log(key);
			return func(...args);
		};
	});
	return traceWrappedHostConfig;
}

type FormInstance = any;

const createHostConfig = (hostCtx: HostContext, callback: () => void) => {
	const hostConfig: Reconciler.HostConfig<
		InstanceType,
		InstanceProps,
		Container,
		Instance,
		TextInstance,
		SuspenseInstance,
		HydratableInstance,
		FormInstance,
		PublicInstance,
		HostContext,
		UpdatePayload,
		ChildSet,
		MyTimeoutHandle,
		NoTimeout
	> = {
		supportsMutation: true,
		supportsPersistence: false,
		supportsHydration: false,

		createInstance(type, props, root, ctx, handle): Instance {
			const { children, key, ...rest } = props;
			const instance = createNode(nextNodeId++, type);

			for (const [k, v] of Object.entries(rest)) {
				if (React.isValidElement(v)) {
					console.error(`React element in props is ignored for key ${k}`);
					continue;
				}
				if (isLazyProp(v)) {
					(instance.lazyProps ??= new Map()).set(k, v[LAZY_PROP_SYMBOL]);
					continue;
				}
				if (typeof v === "function") {
					const { id } = callbackManager.subscribe(v);
					instance.props[k] = id;
					instance.handlers.set(k, id);
				} else {
					instance.props[k] = v;
				}
			}

			return instance;
		},

		createTextInstance() {
			return createNode(ROOT_ID, TEXT_TAG);
		},

		appendInitialChild(parent, child) {
			parent.children.push(child);
			child.parent = parent;
		},

		finalizeInitialChildren(instance, type, props, root, ctx) {
			return false;
		},

		shouldSetTextContent() {
			return false;
		},

		getRootHostContext(root) {
			return ctx;
		},

		getChildHostContext(parentHostContext, type, root) {
			return ctx;
		},

		getPublicInstance(instance) {
			return instance;
		},

		prepareForCommit(container) {
			return null;
		},

		resetAfterCommit() {
			callback();
			return null;
		},

		preparePortalMount(container) {},

		scheduleTimeout: setTimeout,
		cancelTimeout: (id: MyTimeoutHandle) => clearTimeout(id),
		noTimeout: -1,
		scheduleMicrotask: queueMicrotask,

		isPrimaryRenderer: true,

		getInstanceFromNode() {
			return null;
		},

		beforeActiveInstanceBlur() {},
		afterActiveInstanceBlur() {},

		prepareScopeUpdate(scope, instance) {},
		getInstanceFromScope(scope) {
			return null;
		},

		detachDeletedInstance(instance) {},

		appendChild: (parent, child) => place(parent, child),
		appendChildToContainer: (container, child) => place(container, child),
		insertBefore: place,
		insertInContainerBefore: place,
		removeChild: unplace,
		removeChildFromContainer: unplace,

		resetTextContent() {},
		commitTextUpdate() {},
		commitMount() {},

		commitUpdate(instance: Instance, type, prevProps, nextProps, handle) {
			const props = instance.props;
			let changed = false;

			for (const key of Object.keys(props)) {
				if (key === "$t") continue;
				if (!(key in nextProps)) {
					if (instance.handlers.has(key)) releaseHandler(instance, key);
					instance.lazyProps?.delete(key);
					delete props[key];
					changed = true;
				}
			}

			for (const [k, v] of Object.entries(nextProps)) {
				if (k === "children" || k === "key") continue;
				if (React.isValidElement(v)) continue;

				const handlerId = instance.handlers.get(k);

				if (isLazyProp(v)) {
					if (handlerId) {
						releaseHandler(instance, k);
						delete props[k];
						changed = true;
					}
					(instance.lazyProps ??= new Map()).set(k, v[LAZY_PROP_SYMBOL]);
					if (instance.attached) queueLazy(instance);
					continue;
				}

				instance.lazyProps?.delete(k);

				if (typeof v === "function") {
					if (handlerId) {
						callbackManager.setHandler(handlerId, v);
						continue;
					}
					const { id } = callbackManager.subscribe(v);
					instance.handlers.set(k, id);
					props[k] = id;
					changed = true;
					continue;
				}

				if (handlerId) releaseHandler(instance, k);
				else if (isWireEqual(props[k], v)) continue;

				props[k] = v;
				changed = true;
			}

			if (changed && instance.attached) {
				queueProps(instance);
				emitDirty(instance);
			}
		},

		replaceContainerChildren() {},
		hideInstance() {},
		hideTextInstance() {},
		unhideInstance() {},
		unhideTextInstance() {},

		clearContainer(container) {
			for (const child of [...container.children]) unplace(container, child);
		},

		NotPendingTransition: null,
		HostTransitionContext: {} as any,

		setCurrentUpdatePriority(priority) {},

		getCurrentUpdatePriority() {
			return DefaultEventPriority;
		},

		resolveUpdatePriority() {
			return DefaultEventPriority;
		},

		resetFormInstance(form) {},
		requestPostPaintCallback() {},
		shouldAttemptEagerTransition() {
			return false;
		},

		trackSchedulerEvent() {},
		resolveEventType() {
			return null;
		},
		resolveEventTimeStamp() {
			return Date.now();
		},
		maySuspendCommit() {
			return false;
		},

		preloadInstance(type, props) {
			return false;
		},
		startSuspendingCommit() {},
		suspendInstance(type, props) {},
		waitForCommitToBeReady() {
			return null;
		},
	};

	return hostConfig;
};

export type RendererConfig = {
	maxRendersPerSecond?: number;
	onInitialRender: (batch: RenderBatch) => void;
	onUpdate?: (batch: RenderBatch) => void;
};

const MAX_RENDER_PER_SECOND = 60;

const wireChildren = (instance: Instance) =>
	instance.children.filter((child) => !isText(child));

const resolveLazyProps = () => {
	if (pending.lazyNodes.length === 0) return;

	const nodes = pending.lazyNodes;
	pending.lazyNodes = [];

	for (const node of nodes) {
		node.lazyPending = false;
		if (!node.attached || !node.lazyProps || node.lazyProps.size === 0)
			continue;

		let lazyChanged = false;
		for (const [key, resolve] of node.lazyProps) {
			let resolved: unknown;
			try {
				resolved = resolve();
			} catch {
				resolved = undefined;
			}

			const hasKey = key in node.props;
			if (resolved === undefined) {
				if (hasKey) {
					delete node.props[key];
					lazyChanged = true;
				}
			} else if (!hasKey || !isWireEqual(node.props[key], resolved)) {
				node.props[key] = resolved;
				lazyChanged = true;
			}
		}
		node.lazyProps.clear();

		if (lazyChanged) {
			queueProps(node);
			emitDirty(node);
		}
	}
};

const takeBatch = (container: Container): RenderBatch => {
	const batch: RenderBatch = {
		nodes: [],
		children: [],
		removed: pending.removed,
		views: wireChildren(container).map((view) => {
			const root = wireChildren(view).at(-1);
			return {
				root: root?.id ?? ROOT_ID,
				dirty: !root || view.dirtyGen === frameGen,
			};
		}),
	};

	for (const node of pending.nodes) {
		node.propsPending = false;
		if (node.attached) {
			batch.nodes.push([node.id, node.props]);
		}
	}

	for (const node of pending.children) {
		node.childrenPending = false;
		if (!node.attached || node === container) continue;

		batch.children.push([node.id, wireChildren(node).map((child) => child.id)]);
	}

	pending.nodes = [];
	pending.children = [];
	pending.removed = [];

	return batch;
};

export const createRenderer = (config: RendererConfig) => {
	const container = createNode(ROOT_ID, "root");
	container.attached = true;
	container.dirtyGen = frameGen;

	let root: OpaqueRoot | undefined;
	let debounce: NodeJS.Timeout | null = null;
	const debounceInterval = 1000 / MAX_RENDER_PER_SECOND;

	let flushOnCommit = false;

	const flush = () => {
		if (debounce) clearTimeout(debounce);
		debounce = null;

		resolveLazyProps();
		if (container.dirtyGen !== frameGen) return;

		config.onUpdate?.(takeBatch(container));
		callbackManager.flushDeferredRemovals();
		frameGen++;
	};

	const renderImpl = () => {
		if (flushOnCommit) {
			flushOnCommit = false;
			flush();
			return;
		}

		debounce ??= setTimeout(flush, debounceInterval);
	};

	const hostConfig = createHostConfig({}, renderImpl);
	const reconciler = Reconciler(
		process.env.RECONCILER_TRACE === "1" ? traceWrap(hostConfig) : hostConfig,
	);

	return {
		flushSync: (reconciler as any).flushSyncFromReconciler.bind(reconciler),
		/**
		 * Sends what the launcher is waiting for without the delay that groups ordinary updates:
		 * right away if it is already committed, with the next commit otherwise.
		 */
		flushSoon() {
			if (container.dirtyGen === frameGen || pending.lazyNodes.length > 0)
				flush();
			else flushOnCommit = true;
		},
		render(element: ReactElement) {
			if (!root) {
				root = reconciler.createContainer(
					container,
					0,
					null,
					false,
					null,
					"",
					(error) => {
						throw error;
					},
					(error) => {
						throw error;
					},
					(error) => {
						throw error;
					},
					() => {},
					null,
				);
			}

			reconciler.updateContainer(element, root, null, renderImpl);
		},
		unmount() {
			if (!root) return;

			const currentRoot = root;

			(reconciler as any).flushSyncFromReconciler(() => {
				reconciler.updateContainer(null, currentRoot, null, () => {});
			});

			root = undefined;
		},
	};
};
