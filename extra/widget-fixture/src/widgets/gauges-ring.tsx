import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";
import { gaugeItems } from "../gauge-items";

export default function GaugesRing() {
  return (
    <Widget.Gauges isLoading={false} variant={Widget.Gauges.Variant.Ring} actions={<CardActions card="gauges-ring" />}>
      <Widget.EmptyState title="No gauges" subtitle="Never shown by this fixture" />
      {gaugeItems()}
    </Widget.Gauges>
  );
}
