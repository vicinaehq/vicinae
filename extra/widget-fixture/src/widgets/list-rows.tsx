import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";
import { listItems } from "../list-items";

export default function ListRows() {
  return (
    <Widget.List isLoading={false} layout={Widget.List.Layout.Rows} actions={<CardActions card="list-rows" />}>
      <Widget.EmptyState title="No items" subtitle="Never shown by this fixture" />
      {listItems(10)}
    </Widget.List>
  );
}
