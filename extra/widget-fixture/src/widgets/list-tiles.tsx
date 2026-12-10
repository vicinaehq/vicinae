import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";
import { listItems } from "../list-items";

export default function ListTiles() {
  return (
    <Widget.List isLoading={false} layout={Widget.List.Layout.Tiles} actions={<CardActions card="list-tiles" />}>
      <Widget.EmptyState title="No items" subtitle="Never shown by this fixture" />
      {listItems(6)}
    </Widget.List>
  );
}
