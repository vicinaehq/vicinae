const assert = require("node:assert/strict");
const { test } = require("node:test");
const { Clipboard } = require("../dist/api/clipboard.js");
const { Client, RpcTransport } = require("../dist/api/proto/api.js");

test("the system clipboard still serializes the supported content shapes", () => {
	const file = "file:///tmp/clipboard.txt";
	assert.deepEqual(Clipboard.serializeContent(42), { text: "42" });
	assert.deepEqual(Clipboard.serializeContent({ text: "first" }), {
		text: "first",
	});
	assert.deepEqual(
		Clipboard.serializeContent({ html: "<b>second</b>", text: "second" }),
		{
			html: "<b>second</b>",
			text: "second",
		},
	);
	assert.deepEqual(Clipboard.serializeContent({ file: new URL(file) }), {
		urls: [file],
	});
	assert.deepEqual(
		Clipboard.serializeContent({
			urls: [new URL(file), "https://example.com"],
		}),
		{
			urls: [file, "https://example.com"],
		},
	);
});

function useRuntime(t, reply) {
	const requests = [];
	const previous = globalThis.vicinae;
	const transport = new RpcTransport({
		send(message) {
			const { id, method, params } = JSON.parse(message);
			requests.push({ method, params });
			transport.dispatchMessage(
				JSON.stringify({ jsonrpc: "2.0", id, ...reply(method, params) }),
			);
		},
	});
	globalThis.vicinae = { client: new Client(transport) };
	t.after(() => {
		globalThis.vicinae = previous;
	});
	return {
		requests,
		emit(change) {
			transport.dispatchMessage(
				JSON.stringify({
					jsonrpc: "2.0",
					method: "Clipboard/historyChanged",
					params: { change },
				}),
			);
		},
	};
}

test("system clipboard reads include the observation time when available", async (t) => {
	let observedAt;
	useRuntime(t, (method) => {
		assert.equal(method, "Clipboard/readContent");
		return { result: { text: "clipboard text", observedAt } };
	});
	assert.equal("observedAt" in (await Clipboard.read()), false);
	observedAt = 1_780_000_000;
	assert.equal((await Clipboard.read()).observedAt, observedAt);
	assert.equal(await Clipboard.readText(), "clipboard text");
});

test("copying saved history sends only its ID and distinguishes a failed write", async (t) => {
	const { requests } = useRuntime(t, (method, { id }) => {
		assert.equal(method, "Clipboard/copyHistory");
		if (id === "unwritable") return { error: "ClipboardHistory/WriteFailed" };
		if (id === "locked")
			return { error: "ClipboardHistory/DecryptionRequired" };
		return { result: id === "saved-id" };
	});

	assert.equal(await Clipboard.copyHistory("saved-id"), true);
	assert.equal(await Clipboard.copyHistory("missing"), false);
	await assert.rejects(Clipboard.copyHistory("unwritable"), {
		code: "WriteFailed",
	});
	await assert.rejects(Clipboard.copyHistory("locked"), {
		code: "DecryptionRequired",
	});
	assert.deepEqual(requests[0].params, { id: "saved-id" });
});

test("history reads and writes preserve binary bytes and patch semantics", async (t) => {
	const info = {
		id: "local-id",
		createdAt: -3,
		updatedAt: 7,
		pinnedAt: 0,
		preferredMimeType: "text/plain",
		kind: "Text",
		textPreview: "",
		keywords: "",
		keywordsGenerated: false,
		contentHash: "complete-hash",
	};
	const mimeType = "application/octet-stream";
	const data = new Uint8Array([0, 255, 10, 129]);
	const base64 = Buffer.from(data).toString("base64");
	const md5sum = "offer-hash";
	const { requests } = useRuntime(t, (method, params) => {
		switch (method) {
			case "Clipboard/listHistory":
				return {
					result: {
						entries: [{ info, offers: [{ mimeType, md5sum, size: 4 }] }],
						nextCursor: info.id,
					},
				};
			case "Clipboard/readHistory":
				return {
					result:
						params.id === info.id
							? { entry: { info, offers: [{ mimeType, md5sum, base64 }] } }
							: {},
				};
			case "Clipboard/insertHistory":
				return { result: { id: info.id, inserted: false } };
			case "Clipboard/updateHistory":
			case "Clipboard/removeHistory":
				return { result: params.id === info.id };
			default:
				assert.fail(method);
		}
	});

	assert.deepEqual(await Clipboard.listHistory({ cursor: "prev", limit: 2 }), {
		entries: [{ ...info, offers: [{ mimeType, md5sum, size: 4 }] }],
		nextCursor: info.id,
	});
	assert.deepEqual(
		await Clipboard.readHistory(info.id, { mimeTypes: [mimeType] }),
		{
			...info,
			offers: [{ mimeType, md5sum, data }],
		},
	);
	assert.equal(await Clipboard.readHistory("missing"), undefined);
	assert.deepEqual(
		await Clipboard.insertHistory({
			offers: [{ mimeType, data }],
			pinnedAt: 0,
		}),
		{
			id: info.id,
			inserted: false,
		},
	);
	assert.equal(
		await Clipboard.updateHistory(
			info.id,
			{ pinnedAt: null, keywords: "" },
			{ origin: "Import" },
		),
		true,
	);
	assert.equal(
		await Clipboard.updateHistory("missing", { updatedAt: 20 }),
		false,
	);
	assert.equal(
		await Clipboard.removeHistory("missing", { origin: "Import" }),
		false,
	);
	assert.deepEqual(
		requests.map(({ params }) => params),
		[
			{ cursor: "prev", limit: 2 },
			{ id: info.id, mimeTypes: [mimeType] },
			{ id: "missing" },
			{ entry: { offers: [{ mimeType, base64 }], pinnedAt: 0 } },
			{
				id: info.id,
				patch: { clearPin: true, keywords: "" },
				origin: "Import",
			},
			{ id: "missing", patch: { updatedAt: 20 } },
			{ id: "missing", origin: "Import" },
		],
	);
});

test("history rejects invalid inputs and retains specific read errors", async (t) => {
	const { requests } = useRuntime(t, () => ({
		error: "ClipboardHistory/DecryptionRequired",
	}));
	await assert.rejects(Clipboard.listHistory({ limit: 0 }), {
		code: "InvalidInput",
	});
	await assert.rejects(Clipboard.updateHistory("id", { updatedAt: NaN }), {
		code: "InvalidInput",
	});
	await assert.rejects(
		Clipboard.insertHistory({
			offers: [{ mimeType: "text/plain", data: "wrong" }],
		}),
		{
			code: "InvalidOffers",
		},
	);
	assert.equal(requests.length, 0);
	await assert.rejects(Clipboard.readHistory("id"), {
		code: "DecryptionRequired",
	});
});

test("history subscriptions share a session registration and unsubscribe independently", async (t) => {
	const { requests, emit } = useRuntime(t, () => ({ result: null }));
	const events = [];
	const listener = (change) => events.push(change);
	const [first, second] = await Promise.all([
		Clipboard.onHistoryChanged(listener),
		Clipboard.onHistoryChanged(listener),
	]);
	const change = {
		operation: "Removed",
		origin: "Eviction",
		selectionIds: ["a", "b"],
		fields: [],
	};
	emit(change);
	await Promise.resolve();
	assert.deepEqual(events, [change, change]);

	await first.unsubscribe();
	await first.unsubscribe();
	emit(change);
	await Promise.resolve();
	assert.deepEqual(events, [change, change, change]);
	await second.unsubscribe();
	emit(change);
	await Promise.resolve();
	assert.equal(events.length, 3);
	assert.deepEqual(requests, [
		{ method: "Clipboard/setHistoryEvents", params: { enabled: true } },
		{ method: "Clipboard/setHistoryEvents", params: { enabled: false } },
	]);
});
