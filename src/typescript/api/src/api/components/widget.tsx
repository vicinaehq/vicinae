import type React from "react";
import type { ReactNode } from "react";
import { type ColorLike, serializeColorLike } from "../color";
import { environment } from "../environment";
import { type ImageLike, serializeProtoImage } from "../image";
import type * as api from "../proto/api";

type Timestamp = Date | number;

type SerializedWidgetText = { value: string; color?: api.ColorLike };

export type SerializedWidgetAccessory = {
	text?: SerializedWidgetText;
	icon?: api.Image;
	tooltip?: string;
};

export type SerializedWidgetMedia = {
	title: string;
	position: number;
	observedAt: number;
	isPlaying: boolean;
	artist?: string;
	artwork?: api.Image;
	duration?: number;
	appIcon?: api.Image;
};

type WidgetTemplate =
	| "charts"
	| "gauges"
	| "list"
	| "media"
	| "stats"
	| "status"
	| "timer";

export type WidgetIntrinsicProps = {
	template: WidgetTemplate;
	isLoading?: boolean;
	variant?: string;
	layout?: string;
	title?: string;
	subtitle?: string;
	media?: SerializedWidgetMedia;
	endsAt?: number;
	startedAt?: number;
	duration?: number;
	pausedAt?: number;
	color?: api.ColorLike;
	onTogglePlayback?: () => void | Promise<void>;
	onNext?: () => void | Promise<void>;
	onPrevious?: () => void | Promise<void>;
	children?: ReactNode;
};

export type WidgetItemIntrinsicProps = {
	id?: string;
	title?: string;
	subtitle?: string | SerializedWidgetText;
	icon?: api.Image;
	iconTooltip?: string;
	accessories?: SerializedWidgetAccessory[];
	points?: (number | null)[];
	timedPoints?: [number, number | null][];
	color?: api.ColorLike;
	min?: number;
	max?: number;
	referenceLine?: number;
	start?: number;
	end?: number;
	fraction?: number;
	value?: string;
	isStale?: boolean;
	tooltip?: string;
	children?: ReactNode;
};

/** How a `Widget.Gauges` draws its gauges. */
export enum WidgetGaugesVariant {
	Ring = "ring",
	Dial = "dial",
}

/** How a `Widget.List` lays out its items. */
export enum WidgetListLayout {
	Tiles = "tiles",
	Rows = "rows",
}

/**
 * Root-search widgets declared in the manifest's `widgets` array.
 *
 * A widget returns one of the templates below and Vicinae lays it out for the size the user picks.
 * `environment.launchType` is always `LaunchType.Background`.
 * Feedback and setup dialogs (toasts, alerts, preferences, interactive OAuth) only work from a widget action.
 *
 * @category Widgets
 */
export namespace Widget {
	/** Props shared by every widget template. */
	export type Props = {
		/**
		 * Whether data is still loading. The first render with `isLoading={false}` completes the run.
		 */
		isLoading: boolean;
		/** The card's actions. The first one is the primary action. */
		actions?: ReactNode;
	};

	/** Text that can be given a color. */
	export type Text = string | { value: string; color?: ColorLike };

	/** Text, an icon, or both at the end of a list item or chart. */
	export type Accessory = {
		text?: Text;
		icon?: ImageLike;
		tooltip?: string;
	};

	type ItemActions =
		| {
				/** Stable identity within this widget. Do not use the array index. */
				id: string;
				/** The item's own actions. */
				actions?: ReactNode;
		  }
		| { id?: string; actions?: never };

	export namespace EmptyState {
		export type Props = { title: string; subtitle?: string };
	}

	export namespace Charts {
		export type Props = Widget.Props & { children?: ReactNode };
		/** A reading at its time. */
		export type Point = { time: Timestamp; value: number | null };
		export namespace Item {
			export type Props = {
				title: string;
				points: (number | null)[] | Point[];
				accessories?: Accessory[];
				color?: ColorLike;
				min?: number;
				max?: number;
				referenceLine?: number;
				start?: Timestamp;
				end?: Timestamp;
			} & ItemActions;
		}
	}

	export namespace Gauges {
		export type Variant = WidgetGaugesVariant;
		export type Props = Widget.Props & {
			variant?: Variant | "ring" | "dial";
			children?: ReactNode;
		};
		export namespace Item {
			export type Props = {
				title: string;
				subtitle?: string;
				fraction?: number;
				value?: string;
				icon?: ImageLike;
				color?: ColorLike;
				isStale?: boolean;
				tooltip?: string;
			} & ItemActions;
		}
	}

	export namespace List {
		export type Layout = WidgetListLayout;
		export type Props = Widget.Props & {
			layout?: Layout | "tiles" | "rows";
			children?: ReactNode;
		};
		export namespace Item {
			export type Props = {
				title: string;
				subtitle?: Text;
				icon?:
					| ImageLike
					| { value: ImageLike | undefined | null; tooltip: string };
				accessories?: Accessory[];
			} & ItemActions;
		}
	}

	export namespace Media {
		export type Media = {
			title: string;
			position: number;
			observedAt: Timestamp;
			isPlaying: boolean;
			artist?: string;
			artwork?: ImageLike;
			duration?: number;
			appIcon?: ImageLike;
		};
		export type Props = Widget.Props & {
			media?: Media | null | false;
			onTogglePlayback?: () => void | Promise<void>;
			onNext?: () => void | Promise<void>;
			onPrevious?: () => void | Promise<void>;
			children?: ReactNode;
		};
	}

	export namespace Stats {
		export type Props = Widget.Props & { children?: ReactNode };
		export namespace Item {
			export type Props = {
				title: string;
				value: string;
				fraction?: number;
				color?: ColorLike;
				isStale?: boolean;
				tooltip?: string;
			} & ItemActions;
		}
	}

	export namespace Status {
		export type Props = Widget.Props & { title: string; subtitle?: string };
	}

	export namespace Timer {
		export type Props = Widget.Props & {
			title: string;
			subtitle?: string;
			endsAt?: Timestamp;
			startedAt?: Timestamp;
			duration?: number;
			pausedAt?: Timestamp;
			color?: ColorLike;
			children?: ReactNode;
		};
	}
}

const warn = (message: string) => {
	if (environment.isDevelopment) console.warn(`Widget: ${message}`);
};

function toMs(value: Timestamp): number;
function toMs(value: Timestamp | undefined | null): number | undefined;
function toMs(value: Timestamp | undefined | null) {
	if (value === undefined || value === null) return undefined;
	return value instanceof Date ? value.getTime() : value;
}

const serializeText = (text: Widget.Text | undefined) => {
	if (text === undefined || text === null) return undefined;
	if (typeof text === "string") return { value: text };
	return {
		value: text.value,
		color: text.color ? serializeColorLike(text.color) : undefined,
	};
};

const serializeAccessory = (
	accessory: Widget.Accessory,
): SerializedWidgetAccessory => ({
	text: serializeText(accessory.text),
	icon: accessory.icon ? serializeProtoImage(accessory.icon) : undefined,
	tooltip: accessory.tooltip,
});

const isTimedPoint = (point: unknown): point is Widget.Charts.Point =>
	typeof point === "object" && point !== null && "time" in point;

// JSON turns NaN and Infinity into null, which would break the line instead of joining it
const isDrawable = (value: number | null) =>
	value === null || Number.isFinite(value);

const serializePoints = (
	points: Widget.Charts.Item.Props["points"],
	title: string,
) => {
	let dropped = 0;

	if (points.some(isTimedPoint)) {
		const timedPoints: [number, number | null][] = [];
		for (const point of points as Widget.Charts.Point[]) {
			const time = toMs(point.time);
			if (
				time === undefined ||
				!Number.isFinite(time) ||
				!isDrawable(point.value)
			) {
				++dropped;
				continue;
			}
			timedPoints.push([time, point.value]);
		}
		if (dropped > 0)
			warn(`"${title}" has ${dropped} point(s) that aren't numbers: left out`);
		return { timedPoints };
	}

	const values: (number | null)[] = [];
	for (const value of points as (number | null)[]) {
		if (!isDrawable(value)) {
			++dropped;
			continue;
		}
		values.push(value);
	}
	if (dropped > 0)
		warn(`"${title}" has ${dropped} point(s) that aren't numbers: left out`);
	return { points: values };
};

const EmptyState: React.FC<Widget.EmptyState.Props> = (props) => (
	<widget-empty-state {...props} />
);

const ChartsRoot: React.FC<Widget.Charts.Props> = ({
	actions,
	children,
	...props
}) => (
	<widget template="charts" {...props}>
		{children}
		{actions}
	</widget>
);

const ChartsItem: React.FC<Widget.Charts.Item.Props> = ({
	actions,
	accessories,
	color,
	points,
	start,
	end,
	...props
}) => (
	<widget-item
		{...props}
		{...serializePoints(points ?? [], props.title)}
		start={toMs(start)}
		end={toMs(end)}
		color={color ? serializeColorLike(color) : undefined}
		accessories={accessories?.map(serializeAccessory)}
	>
		{actions}
	</widget-item>
);

const GaugesRoot: React.FC<Widget.Gauges.Props> = ({
	actions,
	children,
	...props
}) => (
	<widget template="gauges" {...props}>
		{children}
		{actions}
	</widget>
);

const GaugesItem: React.FC<Widget.Gauges.Item.Props> = ({
	actions,
	icon,
	color,
	...props
}) => (
	<widget-item
		{...props}
		icon={icon ? serializeProtoImage(icon) : undefined}
		color={color ? serializeColorLike(color) : undefined}
	>
		{actions}
	</widget-item>
);

const ListRoot: React.FC<Widget.List.Props> = ({
	actions,
	children,
	...props
}) => (
	<widget template="list" {...props}>
		{children}
		{actions}
	</widget>
);

const ListItem: React.FC<Widget.List.Item.Props> = ({
	actions,
	icon,
	subtitle,
	accessories,
	...props
}) => {
	const withTooltip =
		icon && typeof icon === "object" && "value" in icon && "tooltip" in icon;
	const image = withTooltip ? icon.value : (icon as ImageLike | undefined);

	return (
		<widget-item
			{...props}
			subtitle={serializeText(subtitle)}
			icon={image ? serializeProtoImage(image) : undefined}
			iconTooltip={withTooltip ? icon.tooltip : undefined}
			accessories={accessories?.map(serializeAccessory)}
		>
			{actions}
		</widget-item>
	);
};

const MediaRoot: React.FC<Widget.Media.Props> = ({
	actions,
	children,
	media,
	...props
}) => (
	<widget
		template="media"
		{...props}
		media={
			media
				? {
						...media,
						observedAt: toMs(media.observedAt),
						artwork: media.artwork
							? serializeProtoImage(media.artwork)
							: undefined,
						appIcon: media.appIcon
							? serializeProtoImage(media.appIcon)
							: undefined,
					}
				: undefined
		}
	>
		{children}
		{actions}
	</widget>
);

const StatsRoot: React.FC<Widget.Stats.Props> = ({
	actions,
	children,
	...props
}) => (
	<widget template="stats" {...props}>
		{children}
		{actions}
	</widget>
);

const StatsItem: React.FC<Widget.Stats.Item.Props> = ({
	actions,
	color,
	...props
}) => (
	<widget-item {...props} color={color ? serializeColorLike(color) : undefined}>
		{actions}
	</widget-item>
);

const StatusRoot: React.FC<Widget.Status.Props> = ({ actions, ...props }) => (
	<widget template="status" {...props}>
		{actions}
	</widget>
);

const TimerRoot: React.FC<Widget.Timer.Props> = ({
	actions,
	children,
	color,
	endsAt,
	startedAt,
	pausedAt,
	...props
}) => (
	<widget
		template="timer"
		{...props}
		endsAt={toMs(endsAt)}
		startedAt={toMs(startedAt)}
		pausedAt={toMs(pausedAt)}
		color={color ? serializeColorLike(color) : undefined}
	>
		{children}
		{actions}
	</widget>
);

/**
 * @category Widgets
 */
export const Widget = {
	EmptyState,
	Charts: Object.assign(ChartsRoot, { Item: ChartsItem }),
	Gauges: Object.assign(GaugesRoot, {
		Item: GaugesItem,
		Variant: WidgetGaugesVariant,
	}),
	List: Object.assign(ListRoot, {
		Item: ListItem,
		Layout: WidgetListLayout,
	}),
	Media: MediaRoot,
	Stats: Object.assign(StatsRoot, { Item: StatsItem }),
	Status: StatusRoot,
	Timer: TimerRoot,
};
