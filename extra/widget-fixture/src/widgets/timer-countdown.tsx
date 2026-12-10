import { Color, Widget } from "@raycast/api";
import { useState } from "react";
import { CardActions } from "../fixture-actions";

const LENGTH = 5 * 60_000;

export default function TimerCountdown() {
  const [endsAt] = useState(() => Date.now() + LENGTH);
  return (
    <Widget.Timer
      isLoading={false}
      title="Focus"
      subtitle="Write the docs"
      endsAt={endsAt}
      duration={LENGTH}
      color={Color.Red}
      actions={<CardActions card="timer-countdown" />}
    >
      <Widget.EmptyState title="Ready to focus?" subtitle="Never shown by this fixture" />
    </Widget.Timer>
  );
}
