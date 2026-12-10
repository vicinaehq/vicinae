import { Color, Icon, Widget } from "@raycast/api";
import { ItemActions } from "./fixture-actions";

type Row = {
  id: string;
  title: string;
  subtitle?: Widget.Text;
  icon?: Widget.List.Item.Props["icon"];
  accessories?: Widget.Accessory[];
  displayOnly?: boolean;
};

// Shared by list-tiles (first 6) and list-rows (all 10).
const ROWS: Row[] = [
  {
    id: "1287",
    title: "Add widget docs",
    subtitle: { value: "raycast/extensions", color: Color.Blue },
    icon: { value: { source: Icon.CircleFilled, tintColor: Color.Green }, tooltip: "Open" },
    accessories: [{ text: "#1287" }],
  },
  {
    id: "1290",
    title: "Fix flaky snapshot test",
    subtitle: { value: "raycast/utils", color: Color.Orange },
    icon: { source: Icon.CircleFilled, tintColor: Color.Purple },
    accessories: [{ icon: Icon.Clock, tooltip: "Updated 1d ago" }],
  },
  {
    id: "1301",
    title: "A deliberately very long title that has to be truncated somewhere on narrow cards",
    subtitle: "plain string subtitle that is also rather long",
    icon: Icon.Document,
    accessories: [{ text: "12", icon: Icon.SpeechBubble, tooltip: "Comments" }],
  },
  {
    id: "1302",
    title: "Display-only item (no actions)",
    subtitle: { value: "red subtitle", color: Color.Red },
    icon: { value: Icon.Lock, tooltip: "Locked" },
    accessories: [{ text: { value: "+2.8%", color: Color.Green } }],
    displayOnly: true,
  },
  {
    id: "1303",
    title: "Item with two accessories",
    subtitle: "two-acc",
    icon: { source: Icon.Bug, tintColor: Color.Red },
    accessories: [{ text: "v1.0" }, { icon: { source: Icon.CheckCircle, tintColor: Color.Green }, tooltip: "Passing" }],
  },
  { id: "1304", title: "No icon, no subtitle" },
  { id: "1305", title: "Row seven", subtitle: "seven", icon: Icon.Star, accessories: [{ text: "7" }] },
  { id: "1306", title: "Row eight", subtitle: "eight", icon: Icon.Heart, accessories: [{ text: "8" }] },
  { id: "1307", title: "Row nine", subtitle: "nine", icon: Icon.Bookmark, accessories: [{ text: "9" }] },
  { id: "1308", title: "Row ten", subtitle: "ten", icon: Icon.Flag, accessories: [{ text: "10" }] },
];

export function listItems(count: number) {
  return ROWS.slice(0, count).map((row) =>
    row.displayOnly ? (
      <Widget.List.Item key={row.id} id={row.id} title={row.title} subtitle={row.subtitle} icon={row.icon} accessories={row.accessories} />
    ) : (
      <Widget.List.Item
        key={row.id}
        id={row.id}
        title={row.title}
        subtitle={row.subtitle}
        icon={row.icon}
        accessories={row.accessories}
        actions={<ItemActions item={row.id} />}
      />
    ),
  );
}
