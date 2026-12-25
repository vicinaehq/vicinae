import * as vicinae from "@vicinae/api";
import { transformApp } from "./system.js";

/**
 * An appPicker preference arrives as a vicinae `Application`, while Raycast extensions read the
 * fields of a Raycast `Application`, `bundleId` above all. A preference holds a string, a number, a
 * boolean, an application, or a list of those, so the shape is enough to tell an application apart
 * from the rest.
 */
const isApplication = (value: unknown): value is vicinae.Application => {
	if (typeof value !== "object" || value === null) return false;
	const app = value as Partial<vicinae.Application>;
	return (
		typeof app.id === "string" &&
		typeof app.name === "string" &&
		typeof app.path === "string"
	);
};

const transformValue = (value: unknown): unknown => {
	if (Array.isArray(value)) return value.map(transformValue);
	return isApplication(value) ? transformApp(value) : value;
};

export const getPreferenceValues = <
	T = { [preferenceName: string]: any },
>(): T => {
	const values = vicinae.getPreferenceValues<Record<string, unknown>>();

	return Object.fromEntries(
		Object.entries(values).map(([name, value]) => [
			name,
			transformValue(value),
		]),
	) as T;
};
