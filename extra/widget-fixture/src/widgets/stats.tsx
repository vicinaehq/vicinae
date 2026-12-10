import { Widget } from "@raycast/api";
import { CardActions, ItemActions } from "../fixture-actions";

export default function Stats() {
  return (
    <Widget.Stats isLoading={false} actions={<CardActions card="stats" />}>
      <Widget.EmptyState title="No stats" subtitle="Never shown by this fixture" />
      <Widget.Stats.Item id="steps" title="Steps" value="8,214" fraction={0.82} actions={<ItemActions item="steps" />} />
      <Widget.Stats.Item id="active" title="Active minutes" value="34" fraction={0.57} actions={<ItemActions item="active" />} />
      <Widget.Stats.Item id="stand" title="Stand hours" value="9" fraction={0.75} actions={<ItemActions item="stand" />} />
      <Widget.Stats.Item id="calories" title="Calories" value="1,920" isStale tooltip="Updated 15 minutes ago" actions={<ItemActions item="calories" />} />
    </Widget.Stats>
  );
}
