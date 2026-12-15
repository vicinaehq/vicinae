import { Color, Widget } from "@raycast/api";
import { useState } from "react";
import { CardActions, ItemActions } from "../fixture-actions";

const MINUTE = 60 * 1000;

export default function Charts() {
  const [now] = useState(() => Date.now());
  const latency: Widget.Charts.Point[] = [
    { time: now - 55 * MINUTE, value: 180 },
    { time: now - 40 * MINUTE, value: 210 },
    { time: now - 30 * MINUTE, value: null },
    { time: now - 20 * MINUTE, value: 190 },
    { time: now - 3 * MINUTE, value: 420 },
    { time: now - 2 * MINUTE, value: 380 },
    { time: now - 1 * MINUTE, value: 205 },
  ];
  return (
    <Widget.Charts isLoading={false} actions={<CardActions card="charts" />}>
      <Widget.EmptyState title="No charts" subtitle="Never shown by this fixture" />
      {/* plain numbers, default color */}
      <Widget.Charts.Item id="plain" title="Plain numbers" points={[3, 5, 4, 8, 6, 9, 7, 10, 8, 12]} actions={<ItemActions item="plain" />} />
      {/* green line, colored text accessory */}
      <Widget.Charts.Item
        id="aapl"
        title="AAPL"
        accessories={[{ text: "$231.40" }, { text: { value: "+1.2%", color: Color.Green } }]}
        color={Color.Green}
        points={[224, 226, 225, 229, 228, 230, 231]}
        actions={<ItemActions item="aapl" />}
      />
      {/* red line, colored text accessory */}
      <Widget.Charts.Item
        id="msft"
        title="MSFT"
        accessories={[{ text: "$418.02" }, { text: { value: "-0.4%", color: Color.Red } }]}
        color={Color.Red}
        points={[421, 420, 422, 419, 417, 418]}
        actions={<ItemActions item="msft" />}
      />
      {/* fixed range 0..100 */}
      <Widget.Charts.Item
        id="cpu"
        title="CPU (min 0 max 100)"
        accessories={[{ text: "9%" }]}
        color={Color.Blue}
        points={[6, 8, 7, 12, 9, 8, 9]}
        min={0}
        max={100}
        actions={<ItemActions item="cpu" />}
      />
      {/* timed points with start/end, a null gap and a reference line */}
      <Widget.Charts.Item
        id="p95"
        title="API p95"
        accessories={[{ text: "205 ms" }, { text: "SLO 300" }]}
        color={Color.Magenta}
        points={latency}
        min={0}
        referenceLine={300}
        start={now - 60 * MINUTE}
        end={now}
        actions={<ItemActions item="p95" />}
      />
      {/* fewer than two points, no actions: keeps its place but gets no ⌘N */}
      <Widget.Charts.Item id="single" title="One point only" accessories={[{ text: "42" }]} points={[42]} />
    </Widget.Charts>
  );
}
