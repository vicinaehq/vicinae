import { Color, Icon, Widget } from "@raycast/api";
import { ItemActions } from "./fixture-actions";

// Shared by gauges-ring and gauges-dial so both variants render identical data.
export function gaugeItems() {
  return [
    // icon + subtitle, value defaults to the rounded percentage
    <Widget.Gauges.Item key="cpu" id="cpu" title="CPU" subtitle="12% user, 22% sys" fraction={0.34} icon={Icon.ComputerChip} actions={<ItemActions item="cpu" />} />,
    // no icon, explicit value and color
    <Widget.Gauges.Item key="temp" id="temp" title="Temperature" value="71°C" fraction={0.71} color={Color.Orange} actions={<ItemActions item="temp" />} />,
    // tinted icon, value, subtitle, red
    <Widget.Gauges.Item
      key="disk"
      id="disk"
      title="Disk"
      subtitle="49 GB free of 700 GB"
      value="~50G"
      fraction={0.93}
      color={Color.Red}
      icon={{ source: Icon.HardDrive, tintColor: Color.Red }}
      actions={<ItemActions item="disk" />}
    />,
    // stale reading with a tooltip
    <Widget.Gauges.Item key="gpu" id="gpu" title="GPU" value="40%" fraction={0.4} isStale tooltip="Last read 15 minutes ago" actions={<ItemActions item="gpu" />} />,
    // no fraction (no reading) and no actions
    <Widget.Gauges.Item key="battery" id="battery" title="Battery" subtitle="No reading" />,
    // icon only, no value or subtitle: the title shows beside the ring
    <Widget.Gauges.Item key="mem" id="mem" title="Memory" fraction={0.5} icon={Icon.MemoryChip} color={Color.Purple} actions={<ItemActions item="mem" />} />,
  ];
}
