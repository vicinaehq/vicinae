import * as vicinae from "@vicinae/api";
import type { PathLike } from "fs";

export type RaycastApplication = {
	name: string;
	path: string;
	bundleId: string;
	localizedName: string;
	windowsAppId: string;
};

export const transformApp = (app: vicinae.Application): RaycastApplication => {
	return {
		bundleId: app.id,
		name: app.name,
		path: app.path,
		localizedName: app.name,
		windowsAppId: app.id,
	};
};

export const getApplications = async (
	path?: PathLike,
): Promise<RaycastApplication[]> => {
	const apps = await vicinae.getApplications(path?.toString());

	return apps.map<RaycastApplication>(transformApp);
};

export const getDefaultApplication = async (
	path: PathLike,
): Promise<RaycastApplication> => {
	return transformApp(await vicinae.getDefaultApplication(path.toString()));
};

export const getFrontmostApplication =
	async (): Promise<RaycastApplication> => {
		return transformApp(await vicinae.getFrontmostApplication());
	};

// Raycast accepts an application object, or the name, bundle id or path of one
const resolveAppId = async (
	application?: RaycastApplication | string,
): Promise<string | undefined> => {
	if (!application) return undefined;
	if (typeof application !== "string") {
		// bundleId is optional in Raycast, so fall back to the path or name
		if (application.bundleId) return application.bundleId;
		application = application.path || application.name;
	}

	const apps = await vicinae.getApplications();
	const app = apps.find(
		(app) =>
			app.id === application ||
			app.path === application ||
			app.name === application,
	);

	return app?.id ?? application;
};

export const open = async (
	target: string,
	application?: RaycastApplication | string,
): Promise<void> => {
	await vicinae.open(target, await resolveAppId(application));
};

export const captureException = (exception: unknown): void => {
	// maybe one day, if we have a developer hub...
	console.error("captureException called on", exception);
};

export const showInFinder = (path: PathLike) =>
	vicinae.showInFileBrowser(path, { select: true });

export const getSelectedFinderItems = async (): Promise<{ path: string }[]> => {
	throw new Error("getSelectedFinderItems is not implemented");
};
