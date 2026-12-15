import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";

// Never finishes loading: shows the loading card, then "Widget refresh timed out."
export default function Loading() {
  return (
    <Widget.List isLoading={true} actions={<CardActions card="loading" />}>
      <Widget.EmptyState title="Still loading" subtitle="Never shown by this fixture" />
    </Widget.List>
  );
}
