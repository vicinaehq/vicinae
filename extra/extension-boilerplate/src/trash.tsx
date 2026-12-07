import { Action, ActionPanel, Icon, List, showToast } from "@vicinae/api";
import { existsSync, mkdirSync, readdirSync, writeFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { pathToFileURL } from "node:url";
import { useState } from "react";

// Playground for the trash API: files are created in ~/vicinae-trash-test so they land in the home trash

const TEST_DIR = join(homedir(), "vicinae-trash-test");

const createTestFiles = () => {
	mkdirSync(join(TEST_DIR, "folder"), { recursive: true });
	writeFileSync(join(TEST_DIR, "folder", "nested.txt"), "nested");
	for (const name of ["one.txt", "two.txt", "three.txt"]) {
		writeFileSync(join(TEST_DIR, name), name);
	}
};

const listTestFiles = () =>
	existsSync(TEST_DIR)
		? readdirSync(TEST_DIR).map((name) => join(TEST_DIR, name))
		: [];

export default function TrashPlayground() {
	const [files, setFiles] = useState(listTestFiles);
	const refresh = () => setFiles(listTestFiles());
	const missing = join(TEST_DIR, "does-not-exist.txt");

	const commonActions = (
		<>
			<Action
				title="Create Test Files"
				icon={Icon.Plus}
				onAction={() => {
					createTestFiles();
					refresh();
					showToast({ title: `Created test files in ${TEST_DIR}` });
				}}
			/>
			<Action.Trash title="Trash All" paths={files} onTrash={refresh} />
			<Action.Trash
				title="Trash All + Missing Path"
				paths={[...files, missing]}
				onTrash={refresh}
			/>
		</>
	);

	return (
		<List>
			<List.EmptyView
				title="No test files"
				description={`Create some in ${TEST_DIR}`}
				actions={<ActionPanel>{commonActions}</ActionPanel>}
			/>
			{files.map((file) => (
				<List.Item
					key={file}
					title={file}
					actions={
						<ActionPanel>
							<Action.Trash paths={file} onTrash={refresh} />
							<Action.Trash
								title="Trash via file:// URL"
								paths={pathToFileURL(file)}
								onTrash={refresh}
							/>
							{commonActions}
						</ActionPanel>
					}
				/>
			))}
		</List>
	);
}
