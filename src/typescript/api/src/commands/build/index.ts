import {
	cpSync,
	existsSync,
	mkdirSync,
	mkdtempSync,
	readFileSync,
	renameSync,
	rmSync,
} from "node:fs";
import { dirname, join } from "node:path";
import * as esbuild from "esbuild";
import type { CommandDef } from "../../cli.js";
import ManifestSchema from "../../schemas/manifest.js";
import { updateExtensionTypes } from "../../utils/extension-types.js";
import { Logger } from "../../utils/logger.js";
import {
	extractTools,
	toolEntryPoints,
	widgetEntryPoints,
	writeBuiltManifest,
} from "../../utils/tools.js";
import { typeCheck } from "../../utils/typecheck.js";
import { BUILD_OPTIONS, extensionDataDir } from "../../utils/utils.js";

const build: CommandDef = {
	description: "Build an extension for distribution",
	flags: {
		out: {
			short: "o",
			description:
				"Path to output the compiled extension bundle to. Defaults to Vicinae extension directory.",
		},
		src: {
			short: "s",
			description: "Path to the extension source directory",
			default: process.cwd(),
		},
	},

	async run(flags) {
		const logger = new Logger();
		const src = flags.src ?? process.cwd();
		const pkgPath = join(src, "package.json");

		if (!existsSync(pkgPath)) {
			logger.logError(
				`No package.json found at ${pkgPath}. Does this location point to a valid extension repository?`,
			);
			process.exit(1);
		}

		const json = JSON.parse(readFileSync(pkgPath, "utf8"));
		const e = ManifestSchema.safeParse(json);

		if (e.error) {
			logger.logError(
				`${pkgPath} is not a valid extension manifest: ${e.error}`,
			);
			process.exit(1);
		}

		const manifest = e.data;
		const outDir = flags.out ?? join(extensionDataDir(), manifest.name);

		const doBuild = async (outDir: string) => {
			const entryPoints = manifest.commands.map((cmd) =>
				join("src", `${cmd.name}.tsx`),
			);

			logger.logInfo(`entrypoints [${entryPoints.join(", ")}]`);

			const promises: Promise<unknown>[] = manifest.commands.map((cmd) => {
				const base = join(process.cwd(), "src", `${cmd.name}`);
				const tsxSource = `${base}.tsx`;
				const tsSource = `${base}.ts`;
				let source = tsxSource;

				if (cmd.mode === "view" && !existsSync(tsxSource)) {
					throw new Error(
						`Unable to find view command ${cmd.name} at ${tsxSource}`,
					);
				}

				if (cmd.mode === "no-view") {
					if (!existsSync(tsxSource)) {
						source = tsSource;
						if (!existsSync(tsSource)) {
							throw new Error(
								`Unable to find no-view command ${cmd.name} at ${base}.{ts,tsx}`,
							);
						}
					}
				}

				return esbuild.build({
					...BUILD_OPTIONS,
					entryPoints: [source],
					outdir: outDir,
					minify: true,
				});
			});

			const tools = manifest.tools ?? [];
			if (tools.length > 0) {
				logger.logInfo(`tools [${tools.map((tool) => tool.name).join(", ")}]`);
				promises.push(
					esbuild.build({
						...BUILD_OPTIONS,
						entryPoints: toolEntryPoints(process.cwd(), tools),
						outdir: outDir,
						minify: true,
					}),
				);
			}

			const widgets = manifest.widgets ?? [];
			if (widgets.length > 0) {
				logger.logInfo(
					`widgets [${widgets.map((widget) => widget.name).join(", ")}]`,
				);
				promises.push(
					esbuild.build({
						...BUILD_OPTIONS,
						entryPoints: widgetEntryPoints(process.cwd(), widgets),
						outdir: outDir,
						minify: true,
					}),
				);
			}

			await Promise.all(promises);

			const targetAssets = join(outDir, "assets");

			writeBuiltManifest(process.cwd(), outDir, toolInfo);

			if (existsSync("assets")) {
				cpSync("assets", targetAssets, { force: true, recursive: true });
			} else {
				mkdirSync(targetAssets, { recursive: true });
			}
		};

		process.chdir(src);

		logger.logInfo("Generating extension types...");
		updateExtensionTypes(manifest, src);

		logger.logInfo("Checking types...");
		const check = typeCheck(src);

		if (!check.ok) {
			logger.logError(`Type check failed:\n${check.output}`);
			process.exit(1);
		}

		const toolInfo = extractTools(src, manifest.tools ?? []);

		if (toolInfo.errors.length > 0) {
			logger.logError(
				`Failed to generate tool schemas:\n${toolInfo.errors.join("\n")}`,
			);
			process.exit(1);
		}

		mkdirSync(dirname(outDir), { recursive: true });
		const stagingDir = mkdtempSync(join(dirname(outDir), ".build-"));

		try {
			await doBuild(stagingDir);
			rmSync(outDir, {
				recursive: true,
				force: true,
				maxRetries: 5,
				retryDelay: 100,
			});
			renameSync(stagingDir, outDir);
		} catch (error) {
			rmSync(stagingDir, { recursive: true, force: true });
			throw error;
		}

		logger.logReady(`built extension successfully - output at ${outDir}`);
	},
};

export default build;
