import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";
import { gaugeItems } from "../gauge-items";

export default function GaugesDial() {
  return (
    <Widget.Gauges isLoading={false} variant={Widget.Gauges.Variant.Dial} actions={<CardActions card="gauges-dial" />}>
      <Widget.EmptyState title="No gauges" subtitle="Never shown by this fixture" />
      {gaugeItems()}
    </Widget.Gauges>
  );
}
