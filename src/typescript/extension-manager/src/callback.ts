export type CallbackHandler = (...args: any[]) => void;

/** Runs a handler the launcher activated, such as an action the user picked. */
export type HandlerRunner = (handler: CallbackHandler, args: any[]) => void;

class CallbackManager {
	activateHandler(id: string, args: any[]) {
		if (this.pendingCleanup.has(id) || this.previousCleanup.has(id)) {
			return;
		}

		const handler = this.handlers.get(id);

		if (!handler) {
			console.warn(`activateHandler: no handler registered for id "${id}"`);
			return;
		}

		if (this.runner) this.runner(handler, args);
		else handler(...args);
	}

	setRunner(runner: HandlerRunner) {
		this.runner = runner;
	}

	has(id: string): boolean {
		return this.handlers.has(id);
	}

	removeHandler(id: string): void {
		this.handlers.delete(id);
	}

	deferRemoval(id: string): void {
		this.pendingCleanup.add(id);
	}

	flushDeferredRemovals(): void {
		for (const id of this.previousCleanup) {
			this.handlers.delete(id);
		}
		this.previousCleanup = this.pendingCleanup;
		this.pendingCleanup = new Set();
	}

	setHandler(id: string, handler: CallbackHandler) {
		this.handlers.set(id, handler);
	}

	subscribe(cb: CallbackHandler) {
		const id = this.generateHandlerId();
		this.handlers.set(id, cb);

		return {
			id,
			unsubscribe: () => {
				this.removeHandler(id);
			},
		};
	}

	private generateHandlerId() {
		return `h${(this.nextHandlerId++).toString(36)}`;
	}

	private runner?: HandlerRunner;
	private nextHandlerId = 0;
	private readonly handlers = new Map<string, CallbackHandler>();
	private pendingCleanup = new Set<string>();
	private previousCleanup = new Set<string>();
}

export const callbackManager = new CallbackManager();
