import { Widget } from "@raycast/api";
import { useState } from "react";
import { CardActions } from "../fixture-actions";

export default function TimerStopwatch() {
  // 65 minutes ago, so the time reads h:mm:ss
  const [startedAt] = useState(() => Date.now() - 65 * 60_000);
  return (
    <Widget.Timer isLoading={false} title="Deep work" subtitle="Started 65 min ago" startedAt={startedAt} actions={<CardActions card="timer-stopwatch" />}>
      <Widget.EmptyState title="Not running" subtitle="Never shown by this fixture" />
    </Widget.Timer>
  );
}
