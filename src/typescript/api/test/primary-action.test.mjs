import assert from "node:assert/strict";
import { test } from "node:test";
import React from "react";
import {
	extractPrimaryDeclarativeAction,
	LAZY_PROP_SYMBOL,
	resolvePrimaryActionProp,
} from "../dist/api/components/primary-action.js";
import { Action } from "../dist/api/components/actions.js";
import { ActionPanel } from "../dist/api/components/action-pannel.js";

const h = React.createElement;

const panel = (...children) => h(ActionPanel, null, ...children);

test("OpenInBrowser without title", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.OpenInBrowser, { url: "https://example.com" })),
		),
		{ type: "open-url", target: "https://example.com" },
	);
});

test("OpenInBrowser with title", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenInBrowser, {
					url: "https://example.com",
					title: "Docs",
				}),
			),
		),
		{ type: "open-url", target: "https://example.com", title: "Docs" },
	);
});

test("OpenInBrowser with empty url is opaque", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(h(Action.OpenInBrowser, { url: "" })),
		),
		undefined,
	);
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenInBrowser, { url: "" }),
				h(Action.CopyToClipboard, { content: "x" }),
			),
		),
		undefined,
	);
});

test("OpenInBrowser with onOpen is opaque", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenInBrowser, {
					url: "https://example.com",
					onOpen: () => {},
				}),
			),
		),
		undefined,
	);
});

test("Open with string app", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					title: "Open file",
					target: "/tmp/file.txt",
					app: "com.example.App",
				}),
			),
		),
		{
			type: "open-path",
			target: "/tmp/file.txt",
			title: "Open file",
			app: "com.example.App",
		},
	);
});

test("Open with object app prefers id, then path, then name", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					target: "/tmp/file.txt",
					app: {
						id: "com.example.App",
						path: "/Applications/Foo.app",
						name: "Foo",
					},
				}),
			),
		),
		{
			type: "open-path",
			target: "/tmp/file.txt",
			app: "com.example.App",
		},
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					target: "/tmp/file.txt",
					app: { name: "Foo", path: "/Applications/Foo.app" },
				}),
			),
		),
		{
			type: "open-path",
			target: "/tmp/file.txt",
			app: "/Applications/Foo.app",
		},
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					target: "/tmp/file.txt",
					app: { name: "Foo" },
				}),
			),
		),
		{ type: "open-path", target: "/tmp/file.txt", app: "Foo" },
	);
});

test("Open supports the `application` prop alias", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					target: "/tmp/file.txt",
					application: "com.example.Alias",
				}),
			),
		),
		{
			type: "open-path",
			target: "/tmp/file.txt",
			app: "com.example.Alias",
		},
	);
});

test("Open without app", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.Open, { target: "/tmp/file.txt" })),
		),
		{ type: "open-path", target: "/tmp/file.txt" },
	);
});

test("Open with empty target is opaque", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(panel(h(Action.Open, { target: "" }))),
		undefined,
	);
});

test("Open with onOpen is opaque", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(h(Action.Open, { target: "/tmp/file.txt", onOpen: () => {} })),
		),
		undefined,
	);
});

test("CopyToClipboard with string content", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.CopyToClipboard, { content: "hello" })),
		),
		{ type: "copy-text", target: "hello" },
	);
});

test("CopyToClipboard with number content", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.CopyToClipboard, { content: 42 })),
		),
		{ type: "copy-text", target: "42" },
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.CopyToClipboard, { content: 0 })),
		),
		{ type: "copy-text", target: "0" },
	);
});

test("CopyToClipboard with concealed: true is opaque so secrets are not persisted", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.CopyToClipboard, {
					content: "secret",
					title: "Copy secret",
					concealed: true,
				}),
			),
		),
		undefined,
	);
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.CopyToClipboard, { content: "secret", concealed: true }),
				h(Action.OpenInBrowser, { url: "https://example.com" }),
			),
		),
		undefined,
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.CopyToClipboard, { content: "x", concealed: false })),
		),
		{ type: "copy-text", target: "x" },
	);
});

test("CopyToClipboard bails on onCopy", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.CopyToClipboard, {
					content: "x",
					onCopy: () => {},
				}),
			),
		),
		undefined,
	);
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.CopyToClipboard, { content: "x", onCopy: () => {} }),
				h(Action.OpenInBrowser, { url: "https://example.com" }),
			),
		),
		undefined,
	);
});

test("CopyToClipboard with empty content is opaque", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(h(Action.CopyToClipboard, { content: "" })),
		),
		undefined,
	);
});

test("Paste with string and number content", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.Paste, { content: "hello", title: "Paste it" })),
		),
		{ type: "paste-text", target: "hello", title: "Paste it" },
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(panel(h(Action.Paste, { content: 7 }))),
		{ type: "paste-text", target: "7" },
	);
});

test("Paste bails on onPaste and empty content", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(h(Action.Paste, { content: "x", onPaste: () => {} })),
		),
		undefined,
	);
	assert.equal(
		extractPrimaryDeclarativeAction(panel(h(Action.Paste, { content: "" }))),
		undefined,
	);
});

test("ShowInFinder with path and title", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.ShowInFinder, {
					path: "/tmp/file.txt",
					title: "Reveal",
				}),
			),
		),
		{ type: "reveal-path", target: "/tmp/file.txt", title: "Reveal" },
	);
});

test("ShowInFinder bails on onShow", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.ShowInFinder, {
					path: "/tmp/file.txt",
					onShow: () => {},
				}),
			),
		),
		undefined,
	);
});

test("first declarative action wins without autoFocus", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenInBrowser, { url: "https://a.example" }),
				h(Action.CopyToClipboard, { content: "x" }),
			),
		),
		{ type: "open-url", target: "https://a.example" },
	);
});

test("walks nested sections, fragments, arrays and conditional children", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				false,
				null,
				undefined,
				h(
					React.Fragment,
					null,
					h(
						ActionPanel.Section,
						{ title: "Section" },
						false,
						null,
						h(Action.CopyToClipboard, { content: "nested" }),
					),
				),
			),
		),
		{ type: "copy-text", target: "nested" },
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction([
			null,
			false,
			"",
			0,
			h(Action.ShowInFinder, { path: "/tmp/x" }),
		]),
		{ type: "reveal-path", target: "/tmp/x" },
	);
});

test("empty or missing actions yield undefined", () => {
	assert.equal(extractPrimaryDeclarativeAction(undefined), undefined);
	assert.equal(extractPrimaryDeclarativeAction(null), undefined);
	assert.equal(extractPrimaryDeclarativeAction([]), undefined);
	assert.equal(extractPrimaryDeclarativeAction(panel()), undefined);
});

test("dynamic Action first is opaque even if a declarative action follows", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action, { title: "Custom", onAction: () => {} }),
				h(Action.OpenInBrowser, { url: "https://a.example" }),
			),
		),
		undefined,
	);
});

test("other dynamic actions are opaque first candidates", () => {
	for (const element of [
		h(Action.Push, {
			title: "Push",
			target: h(React.Fragment, null, "x"),
		}),
		h(Action.Trash, { paths: "/tmp/x" }),
		h(Action.SubmitForm, { onSubmit: () => {} }),
		h(Action.RunInTerminal, { title: "Run", args: ["ls"] }),
	]) {
		assert.equal(
			extractPrimaryDeclarativeAction(
				panel(element, h(Action.OpenInBrowser, { url: "https://a.example" })),
			),
			undefined,
		);
	}
});

test("autoFocus declarative overrides an earlier dynamic action", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action, { title: "Custom", onAction: () => {} }),
				h(Action.OpenInBrowser, {
					url: "https://a.example",
					autoFocus: true,
				}),
			),
		),
		{ type: "open-url", target: "https://a.example" },
	);
});

test("autoFocus dynamic overrides an earlier declarative action", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenInBrowser, { url: "https://a.example" }),
				h(Action, {
					title: "Custom",
					onAction: () => {},
					autoFocus: true,
				}),
			),
		),
		undefined,
	);
});

test("first autoFocus declarative wins over an earlier declarative action", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.CopyToClipboard, { content: "first" }),
				h(Action.OpenInBrowser, {
					url: "https://a.example",
					autoFocus: true,
				}),
				h(Action.CopyToClipboard, {
					content: "third",
					autoFocus: true,
				}),
			),
		),
		{ type: "open-url", target: "https://a.example" },
	);
});

test("autoFocus: false does not override", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action, { title: "Custom", onAction: () => {} }),
				h(Action.OpenInBrowser, {
					url: "https://a.example",
					autoFocus: false,
				}),
			),
		),
		undefined,
	);
});

test("unknown custom wrapper first is opaque and never invoked", () => {
	let called = false;
	const CustomWrapper = () => {
		called = true;
		return h(Action.OpenInBrowser, { url: "https://inside.example" });
	};
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(CustomWrapper, null, h(Action.CopyToClipboard, { content: "x" })),
				h(Action.OpenInBrowser, { url: "https://a.example" }),
			),
		),
		undefined,
	);
	assert.equal(called, false);
});

test("Submenu first is opaque and its children are not descended into", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(
					ActionPanel.Submenu,
					{ title: "More" },
					h(Action.CopyToClipboard, { content: "x" }),
				),
				h(Action.OpenInBrowser, { url: "https://a.example" }),
			),
		),
		undefined,
	);
});

test("OpenWith first is opaque", () => {
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenWith, { path: "/tmp/file.txt" }),
				h(Action.OpenInBrowser, { url: "https://a.example" }),
			),
		),
		undefined,
	);
});

test("Submenu after a declarative action does not change the winner", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.OpenInBrowser, { url: "https://a.example" }),
				h(
					ActionPanel.Submenu,
					{ title: "More" },
					h(Action.CopyToClipboard, { content: "x" }),
				),
			),
		),
		{ type: "open-url", target: "https://a.example" },
	);
});

test("unwraps pure stateless Actions wrapper when unwrapComponents is true", () => {
	function StoryActions({ item }) {
		return h(
			ActionPanel,
			{ title: item.title },
			h(
				ActionPanel.Section,
				null,
				item.link && h(Action.OpenInBrowser, { url: item.link }),
				h(Action.CopyToClipboard, { content: item.link, title: "Copy Link" }),
			),
		);
	}

	const tree = h(StoryActions, {
		item: { title: "HN Story", link: "https://news.ycombinator.com/item?id=1" },
	});

	// Default (inside render): never invokes wrapper
	assert.equal(extractPrimaryDeclarativeAction(tree), undefined);

	// Outside render (reconciler flush): unwraps pure wrapper cleanly
	assert.deepEqual(
		extractPrimaryDeclarativeAction(tree, { unwrapComponents: true }),
		{ type: "open-url", target: "https://news.ycombinator.com/item?id=1" },
	);
});

test("unwraps React.memo and React.forwardRef pure wrappers", () => {
	const MemoActions = React.memo(({ url }) =>
		panel(h(Action.OpenInBrowser, { url })),
	);
	const RefActions = React.forwardRef(({ content }, _ref) =>
		panel(h(Action.CopyToClipboard, { content })),
	);

	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			h(MemoActions, { url: "https://memo.dev" }),
			{
				unwrapComponents: true,
			},
		),
		{ type: "open-url", target: "https://memo.dev" },
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(h(RefActions, { content: "copied" }), {
			unwrapComponents: true,
		}),
		{ type: "copy-text", target: "copied" },
	);
});

test("stateful hook-calling wrapper bails cleanly to opaque", () => {
	function StatefulActions({ url }) {
		const [val] = React.useState(url);
		return panel(h(Action.OpenInBrowser, { url: val }));
	}

	assert.equal(
		extractPrimaryDeclarativeAction(
			h(StatefulActions, { url: "https://hooks.dev" }),
			{ unwrapComponents: true },
		),
		undefined,
	);
});

test("class component and throwing wrapper bail cleanly to opaque", () => {
	class ClassActions extends React.Component {
		render() {
			return panel(h(Action.OpenInBrowser, { url: "https://class.dev" }));
		}
	}
	function ThrowingActions() {
		throw new Error("boom");
	}

	assert.equal(
		extractPrimaryDeclarativeAction(h(ClassActions, null), {
			unwrapComponents: true,
		}),
		undefined,
	);
	assert.equal(
		extractPrimaryDeclarativeAction(h(ThrowingActions, null), {
			unwrapComponents: true,
		}),
		undefined,
	);
});

test("resolvePrimaryActionProp resolves inline immediately and defers wrappers", () => {
	const inline = resolvePrimaryActionProp(
		panel(h(Action.OpenInBrowser, { url: "https://inline.dev" })),
	);
	assert.deepEqual(inline, { type: "open-url", target: "https://inline.dev" });

	let called = false;
	function Wrapper({ url }) {
		called = true;
		return panel(h(Action.OpenInBrowser, { url }));
	}

	const lazy = resolvePrimaryActionProp(
		h(Wrapper, { url: "https://lazy.dev" }),
	);
	assert.equal(called, false);
	assert.equal(typeof lazy?.[LAZY_PROP_SYMBOL], "function");
	assert.deepEqual(lazy[LAZY_PROP_SYMBOL](), {
		type: "open-url",
		target: "https://lazy.dev",
	});
	assert.equal(called, true);
});

test("OpenInBrowser rejects unsafe URL schemes and allows http/https/mailto", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(h(Action.OpenInBrowser, { url: "mailto:user@example.com" })),
		),
		{ type: "open-url", target: "mailto:user@example.com" },
	);
	for (const url of [
		"file:///etc/passwd",
		"smb://host/share",
		"ssh://user@host",
		"vicinae://extensions/foo/bar",
		"javascript:alert(1)",
	]) {
		assert.equal(
			extractPrimaryDeclarativeAction(panel(h(Action.OpenInBrowser, { url }))),
			undefined,
			`expected ${url} to be rejected`,
		);
	}
});

test("Open supports bundleId, classifies web URLs as open-url, and rejects unsafe schemes", () => {
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					target: "/tmp/doc.pdf",
					app: { bundleId: "com.apple.Preview" },
				}),
			),
		),
		{ type: "open-path", target: "/tmp/doc.pdf", app: "com.apple.Preview" },
	);
	assert.deepEqual(
		extractPrimaryDeclarativeAction(
			panel(
				h(Action.Open, {
					target: "https://example.com/docs",
					app: "firefox",
				}),
			),
		),
		{
			type: "open-url",
			target: "https://example.com/docs",
			app: "firefox",
		},
	);
	for (const target of [
		"file:///etc/passwd",
		"vicinae://settings",
		"ssh://example.com",
	]) {
		assert.equal(
			extractPrimaryDeclarativeAction(panel(h(Action.Open, { target }))),
			undefined,
			`expected ${target} to be rejected`,
		);
	}
});

test("rejecting async wrapper does not trigger UnhandledPromiseRejection", async () => {
	let unhandled = false;
	const onUnhandled = () => {
		unhandled = true;
	};
	process.on("unhandledRejection", onUnhandled);
	try {
		async function RejectingWrapper() {
			throw new Error("async boom");
		}
		assert.equal(
			extractPrimaryDeclarativeAction(h(RejectingWrapper, null), {
				unwrapComponents: true,
			}),
			undefined,
		);
		await new Promise((resolve) => setTimeout(resolve, 20));
		assert.equal(unhandled, false);
	} finally {
		process.off("unhandledRejection", onUnhandled);
	}
});

test("throwing iterable does not crash extraction", () => {
	const badIterable = {
		[Symbol.iterator]() {
			return {
				next() {
					throw new Error("iterator boom");
				},
			};
		},
	};
	assert.equal(extractPrimaryDeclarativeAction(panel(badIterable)), undefined);
});

test("throwing wrapper blocks later autoFocus action from shadowing it", () => {
	function StatefulWrapper() {
		throw new Error("invalid hook call");
	}
	assert.equal(
		extractPrimaryDeclarativeAction(
			panel(
				h(StatefulWrapper, null),
				h(Action.OpenInBrowser, {
					url: "https://later.example",
					autoFocus: true,
				}),
			),
			{ unwrapComponents: true },
		),
		undefined,
	);
});

test("resolvePrimaryActionProp short-circuits when runtime extraction flag is false", () => {
	const prev = globalThis.vicinae;
	try {
		globalThis.vicinae = { extractPrimaryAction: false };
		assert.equal(
			resolvePrimaryActionProp(
				panel(h(Action.OpenInBrowser, { url: "https://example.com" })),
			),
			undefined,
		);

		globalThis.vicinae = { extractPrimaryAction: true };
		assert.deepEqual(
			resolvePrimaryActionProp(
				panel(h(Action.OpenInBrowser, { url: "https://example.com" })),
			),
			{ type: "open-url", target: "https://example.com" },
		);
	} finally {
		if (prev === undefined) delete globalThis.vicinae;
		else globalThis.vicinae = prev;
	}
});
