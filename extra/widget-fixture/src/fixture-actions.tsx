import { Action, ActionPanel, Icon, showHUD } from "@raycast/api";

// Card-level actions used by every fixture widget. The HUD names the card, so Enter / click are observable.
export function CardActions(props: { card: string }) {
  return (
    <ActionPanel>
      <Action title={`Primary: ${props.card}`} icon={Icon.Star} onAction={() => showHUD(`card primary: ${props.card}`)} />
      <Action.CopyToClipboard title="Copy Card Name" content={props.card} />
      <Action
        title="Third Card Action"
        icon={Icon.Bolt}
        shortcut={{ modifiers: ["cmd", "shift"], key: "t" }}
        onAction={() => showHUD(`third card action: ${props.card}`)}
      />
    </ActionPanel>
  );
}

// Item-level actions. The HUD names the item, so clicks and ⌘1…⌘9 are observable.
export function ItemActions(props: { item: string }) {
  return (
    <ActionPanel>
      <Action title={`Item: ${props.item}`} icon={Icon.Dot} onAction={() => showHUD(`item action: ${props.item}`)} />
      <Action.CopyToClipboard title="Copy Item Id" content={props.item} />
    </ActionPanel>
  );
}
