import type React from "react";
import type { Environment } from "./environment";

/**
 * Set by the runtime of surfaces that run without the user asking, such as widgets,
 * where feedback and setup UI may only be opened from an action.
 */
export interface InteractionPolicy {
	/** Throws when `api` is called outside an action. */
	assertInteractive(api: string): void;
	/** Time spent waiting on `task` (an alert, a sign-in) does not count towards the action's time limit. */
	excludeFromActionTime<T>(task: Promise<T>): Promise<T>;
	/** Throws when the API is not available at all. */
	assertAvailable(api: string): void;
}

export interface VicinaGlobal {
	client: any;
	environ: Environment;
	preferences: any;
	navigationContext: React.Context<any>;
	interaction?: InteractionPolicy;
}

export const getGlobal = () => (globalThis as any).vicinae as VicinaGlobal;

export const assertInteractive = (api: string) =>
	getGlobal().interaction?.assertInteractive(api);

export const assertAvailable = (api: string) =>
	getGlobal().interaction?.assertAvailable(api);

export const excludeFromActionTime = <T>(task: Promise<T>): Promise<T> =>
	getGlobal().interaction?.excludeFromActionTime(task) ?? task;
