import { getPreferenceValues, Widget } from "@raycast/api";
import { CardActions } from "../fixture-actions";

// The manifest declares a required "apiToken" with no default: until it is set the card shows "Set Up Extension".
export default function Prefs() {
  const { apiToken } = getPreferenceValues<{ apiToken: string }>();
  return <Widget.Status isLoading={false} title="Preferences set" subtitle={`token length ${apiToken.length}`} actions={<CardActions card="prefs" />} />;
}
