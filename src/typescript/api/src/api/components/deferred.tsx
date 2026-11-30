import { type ReactNode, useState } from "react";

/**
 * Children are only rendered once the launcher asks for them, and dropped when it lets go of them.
 * Until then they cost nothing: no component below runs and no node is created.
 */
export const Deferred = ({ children }: { children: ReactNode }) => {
	const [mounted, setMounted] = useState(false);

	return (
		<deferred mounted={mounted} onMount={setMounted}>
			{mounted ? children : null}
		</deferred>
	);
};
