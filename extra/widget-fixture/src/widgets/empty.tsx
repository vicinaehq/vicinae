import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";

export default function Empty() {
  return (
    <Widget.List isLoading={false} actions={<CardActions card="empty" />}>
      <Widget.EmptyState title="No issues assigned" subtitle="You're all caught up" />
    </Widget.List>
  );
}
