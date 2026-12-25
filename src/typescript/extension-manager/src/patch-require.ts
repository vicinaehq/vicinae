import * as fs from "node:fs";
import Module from "node:module";
import * as path from "node:path";
import type { EnvironmentType } from "./types";

/**
 * Finds the entry file of a package that Raycast's prebuild exports only under the `"./"` key, which
 * Node refuses. Raycast writes that key when a dependent requires the package with a trailing slash,
 * as `readable-stream` does for `string_decoder/`.
 */
const resolveLegacySubpath = (request: string, from: string): string | null => {
	const name = request.slice(0, -1);
	const segments = name.split("/");
	const isPackageName = name.startsWith("@")
		? segments.length === 2
		: segments.length === 1;

	if (!isPackageName) return null;

	for (let dir = from; ; dir = path.dirname(dir)) {
		const packageDir = path.join(dir, "node_modules", name);
		const manifestPath = path.join(packageDir, "package.json");

		if (fs.existsSync(manifestPath)) {
			const manifest = JSON.parse(fs.readFileSync(manifestPath, "utf8"));
			const { exports } = manifest;
			const entry =
				typeof exports === "string"
					? exports
					: (exports?.["./"] ?? exports?.["."] ?? manifest.main ?? "index.js");

			return typeof entry === "string" ? path.join(packageDir, entry) : null;
		}

		if (dir === path.dirname(dir)) return null;
	}
};

const injectJsxGlobals = () => {
	const { jsx, jsxs, Fragment } = require("react/jsx-runtime");
	const { createElement } = require("react");

	const isKey = (v: unknown) =>
		v === undefined || typeof v === "string" || typeof v === "number";

	const safeJsx =
		(original: typeof jsx) =>
		(type: React.ElementType, props: any, ...rest: unknown[]) => {
			props ??= {};
			const classic =
				rest.length > 1 ||
				(rest.length === 1 && !isKey(rest[0])) ||
				"key" in props;
			if (classic) return createElement(type, props, ...rest);
			return original(type, props, rest[0] as React.Key);
		};

	(globalThis as any)._jsx = safeJsx(jsx);
	(globalThis as any)._jsxs = safeJsx(jsxs);
	(globalThis as any)._jsxFragment = Fragment;
};

export const patchRequire = (env: EnvironmentType) => {
	// we do not want NODE_ENV to be set in the extension worker as it will get inherited by
	// child processes which may yield to a lot of unexpected behaviour.
	process.env.NODE_ENV = env; // we need this in order to load the right React bundle
	const reconciler = require("react-reconciler");
	const react = require("react");
	const jsxRuntime = require("react/jsx-runtime");
	const api = require("@vicinae/api");
	const apiCompat = require("@vicinae/raycast-api-compat");
	delete process.env.NODE_ENV;

	// resolved on module namespaces by bundler/promise interop; must stay undefined
	const MODULE_INTEROP_KEYS = new Set(["__esModule", "default", "then"]);

	// unknown symbols resolve to a throwing stub instead of undefined, so
	// extensions using @raycast/api features we don't know about fail loudly
	const raycastApi = new Proxy(apiCompat, {
		get: (target, prop, receiver) => {
			if (typeof prop === "symbol" || prop in target)
				return Reflect.get(target, prop, receiver);
			if (MODULE_INTEROP_KEYS.has(prop)) return undefined;
			return apiCompat.unsupported(prop);
		},
	});

	const requireOverrides: Record<string, any> = {
		react: () => react,
		"react/jsx-runtime": () => jsxRuntime,
		"react-reconciler": () => reconciler,
		"@vicinae/api": () => api,
		"@raycast/api": () => raycastApi,
	};
	const originalRequire = Module.prototype.require;

	injectJsxGlobals();

	// @ts-ignore
	Module.prototype.require = function (id: string) {
		const override = requireOverrides[id];

		if (override) return override();

		try {
			return originalRequire.call(this, id);
		} catch (error) {
			const refusedSubpath =
				(error as NodeJS.ErrnoException)?.code ===
					"ERR_PACKAGE_PATH_NOT_EXPORTED" && id.endsWith("/");
			const entry = refusedSubpath ? resolveLegacySubpath(id, this.path) : null;

			if (!entry) throw error;

			return originalRequire.call(this, entry);
		}
	};
};
