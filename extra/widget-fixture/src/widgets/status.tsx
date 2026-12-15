import { Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";

export default function Status() {
  return <Widget.Status isLoading={false} title="All systems operational" subtitle="Checked at 09:41" actions={<CardActions card="status" />} />;
}
