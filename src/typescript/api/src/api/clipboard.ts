import { Buffer } from "node:buffer";
import type { PathLike } from "node:fs";
import { fileURLToPath, pathToFileURL } from "node:url";
import { getClient } from "./client";
import type {
	ClipboardContent,
	ClipboardHistoryChange,
	ClipboardHistoryInfo,
	ClipboardHistoryMutationOrigin,
	ClipboardHistoryOfferInfo,
} from "./proto/api";

/**
 * Access system clipboard and clipboard history features.
 *
 * @category Clipboard
 */
export namespace Clipboard {
	export type Content =
		| { text: string }
		| { file: PathLike }
		| { urls: Array<string | URL> }
		| { html: string; text?: string };

	export type ReadContent = {
		text?: string;
		file?: string;
		html?: string;
		urls?: string[];
		/** Unix seconds when Vicinae observed the live selection, when known. */
		observedAt?: number;
	};

	export type CopyOptions = {
		concealed?: boolean;
	};

	export function serializeContent(
		content: string | number | Clipboard.Content,
	): ClipboardContent {
		if (typeof content !== "object") return { text: `${content}` };
		if ("file" in content && content.file) {
			const { file } = content;
			return {
				urls: [
					file instanceof URL ? file.href : pathToFileURL(file.toString()).href,
				],
			};
		}
		if ("urls" in content && content.urls) {
			return { urls: content.urls.map((url) => url.toString()) };
		}
		const text = "text" in content ? content.text : undefined;
		if ("html" in content && content.html) return { html: content.html, text };
		return { text };
	}

	/**
	 * Copy the provided content in the clipboard.
	 * The `concealed` option can be passed so that the created clipboard selection
	 * does not get indexed by the Vicinae clipboard manager.
	 */
	export async function copy(
		text: string | number | Clipboard.Content,
		options: Clipboard.CopyOptions = {},
	) {
		await getClient().Clipboard.copy(serializeContent(text), {
			concealed: options.concealed ?? false,
		});
	}

	/**
	 * Paste the provided clipboard content to the active window.
	 * If the environment does not support either getting the active window
	 * or pasting content to it directly, this will fallback to a regular
	 * clipboard copy.
	 */
	export async function paste(text: string | number | Clipboard.Content) {
		await getClient().Clipboard.paste(serializeContent(text));
	}

	/**
	 * Read the current clipboard content and its observation time, when known.
	 *
	 * ```ts
	 * const { text, html, file } = await Clipboard.read();
	 * ```
	 */
	export async function read(): Promise<Clipboard.ReadContent> {
		const content = await getClient().Clipboard.readContent();
		const fileUrl = content.urls?.find((url) => url.startsWith("file:"));
		let file: string | undefined;

		if (fileUrl) {
			try {
				file = fileURLToPath(fileUrl);
			} catch {
				// Ignore malformed file URLs supplied by another application.
			}
		}

		return {
			text: content.text,
			html: content.html,
			urls: content.urls,
			file,
			...(content.observedAt === undefined
				? {}
				: { observedAt: content.observedAt }),
		};
	}

	/**
	 * Read the text representation of the current clipboard data. If the data is not text at all, this
	 * returns an empty string.
	 * If you want to read optional html or file path, consider @see {Clipboard.read}
	 * Note: the offset option is not yet implemented.
	 *
	 * ```ts
	 * const text = await Clipboard.readText();
	 * ```
	 */
	export async function readText(): Promise<string> {
		return read().then((r) => r.text ?? "");
	}

	/**
	 * Clear the current clipboard content.
	 */
	export async function clear() {
		await getClient().Clipboard.clear();
	}

	export type HistoryOfferInput = { mimeType: string; data: Uint8Array };
	export type HistoryOffer = HistoryOfferInput & { md5sum: string };
	export type HistorySummary = ClipboardHistoryInfo & {
		offers: ClipboardHistoryOfferInfo[];
	};
	export type HistoryEntry = ClipboardHistoryInfo & { offers: HistoryOffer[] };
	export type HistoryPage = { entries: HistorySummary[]; nextCursor?: string };

	export type HistoryInsert = {
		offers: readonly HistoryOfferInput[];
		sourceApp?: string;
		/** Unix seconds. Defaults to the current time. */
		createdAt?: number;
		/** Unix seconds. Defaults to the creation time. */
		updatedAt?: number;
		/** Unix seconds. Omit to leave the entry unpinned. */
		pinnedAt?: number;
		keywords?: string;
	};

	export type HistoryPatch = {
		/** Replaces the entire set of offers. */
		offers?: readonly HistoryOfferInput[];
		updatedAt?: number;
		/** Unix seconds. Omit to keep the pin or pass null to unpin. */
		pinnedAt?: number | null;
		/** Pass an empty string to clear the user keywords. */
		keywords?: string;
	};

	export type HistoryMutationOptions = {
		/** Use `Import` for changes received from a peer. Defaults to `Local`. */
		origin?: ClipboardHistoryMutationOrigin;
	};
	export type HistoryChange = ClipboardHistoryChange;
	export type HistorySubscription = { unsubscribe(): Promise<void> };
	export type HistoryErrorCode =
		| (typeof HISTORY_ERROR_CODES)[number]
		| "RpcError";

	export class HistoryError extends Error {
		constructor(
			public readonly code: HistoryErrorCode,
			message: string,
		) {
			super(message);
			this.name = "Clipboard.HistoryError";
		}
	}

	/**
	 * List saved entries in stable local ID order without reading their payloads.
	 * Pass `nextCursor` to get the next page. Each scan reads current history.
	 */
	export async function listHistory({
		cursor,
		limit,
	}: {
		cursor?: string;
		limit?: number;
	} = {}): Promise<HistoryPage> {
		if (
			limit !== undefined &&
			(!Number.isInteger(limit) || limit < 1 || limit > 500)
		) {
			throw new HistoryError(
				"InvalidInput",
				"History page size must be an integer from 1 to 500.",
			);
		}
		const page = await historyRequest(
			getClient().Clipboard.listHistory(cursor, limit),
		);
		return {
			entries: page.entries.map(({ info, offers }) => ({ ...info, offers })),
			nextCursor: page.nextCursor ?? undefined,
		};
	}

	/**
	 * Read the latest saved entry. Omit `mimeTypes` or pass an empty list to get
	 * every offer. The content hash always describes the full selection.
	 */
	export async function readHistory(
		id: string,
		{ mimeTypes }: { mimeTypes?: string[] } = {},
	): Promise<HistoryEntry | undefined> {
		const { entry } = await historyRequest(
			getClient().Clipboard.readHistory(id, mimeTypes),
		);
		if (!entry) return undefined;
		return {
			...entry.info,
			offers: entry.offers.map(({ mimeType, md5sum, base64 }) => ({
				mimeType,
				md5sum,
				data: Uint8Array.from(Buffer.from(base64, "base64")),
			})),
		};
	}

	/**
	 * Copy the saved entry to the system clipboard using its stored offers.
	 * The write is concealed and preserves history recency. Returns false if the
	 * entry is gone, or throws if its data cannot be read or the backend rejects the write.
	 */
	export async function copyHistory(id: string): Promise<boolean> {
		return historyRequest(getClient().Clipboard.copyHistory(id));
	}

	/**
	 * Import an entry directly into history. A full-offer duplicate returns
	 * the existing local ID and leaves that entry's metadata intact.
	 */
	export async function insertHistory({
		offers,
		sourceApp,
		createdAt,
		updatedAt,
		pinnedAt,
		keywords,
	}: HistoryInsert): Promise<{ id: string; inserted: boolean }> {
		validateTimestamps(createdAt, updatedAt, pinnedAt);
		return historyRequest(
			getClient().Clipboard.insertHistory({
				offers: encodeOffers(offers),
				sourceApp,
				createdAt,
				updatedAt,
				pinnedAt,
				keywords,
			}),
		);
	}

	/** Apply a patch in one transaction. Returns false if the entry is gone. */
	export async function updateHistory(
		id: string,
		patch: HistoryPatch,
		{ origin }: HistoryMutationOptions = {},
	): Promise<boolean> {
		validateTimestamps(
			patch.updatedAt,
			patch.pinnedAt === null ? undefined : patch.pinnedAt,
		);
		return historyRequest(
			getClient().Clipboard.updateHistory(
				id,
				{
					offers:
						patch.offers === undefined ? undefined : encodeOffers(patch.offers),
					updatedAt: patch.updatedAt,
					pinnedAt: patch.pinnedAt ?? undefined,
					clearPin: patch.pinnedAt === null ? true : undefined,
					keywords: patch.keywords,
				},
				origin,
			),
		);
	}

	/** Remove a saved entry. Returns false if it was already gone. */
	export async function removeHistory(
		id: string,
		{ origin }: HistoryMutationOptions = {},
	): Promise<boolean> {
		return historyRequest(getClient().Clipboard.removeHistory(id, origin));
	}

	/** Subscribe to committed history changes during the active command. */
	export function onHistoryChanged(
		listener: (change: HistoryChange) => void | Promise<void>,
	): Promise<HistorySubscription> {
		return subscribeToHistory(getClient().Clipboard, listener);
	}
}

const HISTORY_ERROR_CODES = [
	"InvalidInput",
	"InvalidOffers",
	"OfferNotFound",
	"DataUnavailable",
	"DataCorrupted",
	"DecryptionRequired",
	"DecryptionFailed",
	"DatabaseError",
	"PersistenceError",
	"WriteFailed",
] as const;

async function historyRequest<T>(request: Promise<T>): Promise<T> {
	try {
		return await request;
	} catch (error) {
		const message = error instanceof Error ? error.message : String(error);
		const code = HISTORY_ERROR_CODES.find(
			(value) => message === `ClipboardHistory/${value}`,
		);
		throw new Clipboard.HistoryError(code ?? "RpcError", code ?? message);
	}
}

function validateTimestamps(...timestamps: (number | undefined)[]) {
	if (
		timestamps.some(
			(value) => value !== undefined && !Number.isSafeInteger(value),
		)
	) {
		throw new Clipboard.HistoryError(
			"InvalidInput",
			"History timestamps must be safe integers in Unix seconds.",
		);
	}
}

function encodeOffers(offers: readonly Clipboard.HistoryOfferInput[]) {
	return offers.map(({ mimeType, data }) => {
		if (!(data instanceof Uint8Array)) {
			throw new Clipboard.HistoryError(
				"InvalidOffers",
				"History offer data must be a Uint8Array.",
			);
		}
		return { mimeType, base64: Buffer.from(data).toString("base64") };
	});
}

type ClipboardClient = ReturnType<typeof getClient>["Clipboard"];
type HistoryListener = (
	change: Clipboard.HistoryChange,
) => void | Promise<void>;
type HistoryListeners = {
	listeners: Set<HistoryListener>;
	pending: Promise<unknown>;
	subscription?: ReturnType<ClipboardClient["historyChanged"]>;
};
const historyListeners = new WeakMap<ClipboardClient, HistoryListeners>();

function serializeSubscription<T>(
	state: HistoryListeners,
	operation: () => Promise<T>,
): Promise<T> {
	const next = state.pending.then(operation);
	state.pending = next.catch(() => {});
	return next;
}

function subscribeToHistory(
	client: ClipboardClient,
	listener: HistoryListener,
): Promise<Clipboard.HistorySubscription> {
	let state = historyListeners.get(client);
	if (!state) {
		state = { listeners: new Set(), pending: Promise.resolve() };
		historyListeners.set(client, state);
	}
	const { listeners } = state;
	// Each registration gets its own handle even if they share a callback.
	const registration: HistoryListener = (change) => listener(change);
	const subscriptions = state;

	return serializeSubscription(subscriptions, async () => {
		listeners.add(registration);
		if (listeners.size === 1) {
			const subscription = client.historyChanged((change) => {
				for (const callback of listeners) {
					void Promise.resolve()
						.then(() => {
							if (listeners.has(callback)) return callback(change);
						})
						.catch((error: unknown) =>
							console.error("Clipboard history listener failed", error),
						);
				}
			});
			subscriptions.subscription = subscription;
			try {
				await historyRequest(client.setHistoryEvents(true));
			} catch (error) {
				listeners.delete(registration);
				subscription.unsubscribe();
				subscriptions.subscription = undefined;
				throw error;
			}
		}

		let unsubscribe: Promise<void> | undefined;
		return {
			unsubscribe: () => {
				unsubscribe ??= serializeSubscription(subscriptions, async () => {
					listeners.delete(registration);
					if (listeners.size !== 0) return;
					subscriptions.subscription?.unsubscribe();
					subscriptions.subscription = undefined;
					await historyRequest(client.setHistoryEvents(false));
				});
				return unsubscribe;
			},
		};
	});
}
