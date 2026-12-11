import type { Environment } from "@vicinae/api";
import type { Client } from "./proto/api";
import type { createRenderer } from "./reconciler";

type VicinaGlobal = {
	client: Client;
	environ: Environment;
	preferences: any;
	navigationContext: any;
	renderer?: ReturnType<typeof createRenderer>;
	// read by @vicinae/api: feedback and setup UI that may only open from an action
	interaction?: {
		assertInteractive(api?: string): void;
		excludeFromActionTime<T>(task: Promise<T>): Promise<T>;
		assertAvailable(api: string): void;
	};
};

type Global = typeof globalThis & {
	vicinae: VicinaGlobal;
};

(globalThis as Global).vicinae = {
	environ: {} as any,
	preferences: {} as any,
	client: {} as any,
	navigationContext: undefined as any,
};

export const globalState = (globalThis as Global).vicinae;
