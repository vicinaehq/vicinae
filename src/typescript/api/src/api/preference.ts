import { getClient } from "./client";
import { closeMainWindow } from "./controls";
import { assertInteractive, getGlobal } from "./globals";

export const getPreferenceValues = <
	T = { [preferenceName: string]: any },
>(): T => {
	return getGlobal().preferences;
};

/**
 * Opens the extension preferences in the vicinae settings window.
 */
export const openExtensionPreferences = async (): Promise<void> => {
	assertInteractive("openExtensionPreferences");
	await getClient().Command.openExtensionPreferences();
	await closeMainWindow();
};

/**
 * Open the command preferences in the vicinae settings window.
 */
export const openCommandPreferences = async (): Promise<void> => {
	assertInteractive("openCommandPreferences");
	await getClient().Command.openCommandPreferences();
	await closeMainWindow();
};
