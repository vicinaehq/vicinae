import * as vicinae from "@vicinae/api";
import type { ComponentProps } from "react";
import { open, type RaycastApplication } from "../system.js";

type OpenProps = Omit<vicinae.Action.Open.Props, "app"> & {
	application?: RaycastApplication | string;
	onOpen?: (target: string) => void;
};

const Open = ({ target, application, onOpen, ...props }: OpenProps) => {
	return (
		<vicinae.Action
			{...props}
			onAction={async () => {
				await open(target, application);
				onOpen?.(target);
			}}
		/>
	);
};

// a new object, so Action.Open of extensions using @vicinae/api stays untouched
export const Action = Object.assign(
	(props: ComponentProps<typeof vicinae.Action>) => (
		<vicinae.Action {...props} />
	),
	vicinae.Action,
	{ Open },
);
