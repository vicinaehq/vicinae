import { Icon, Widget } from "@raycast/api";
import { useState } from "react";
import { CardActions } from "../fixture-actions";

const TRACKS = [
  { title: "Fixture Track One", artist: "The Deterministics" },
  { title: "Fixture Track Two", artist: "Static Data Ensemble" },
  { title: "Fixture Track Three", artist: "No Network Allowed" },
];
const DURATION = 240;

type Playback = { track: number; position: number; observedAt: number; isPlaying: boolean };

// Position right now, so toggling keeps progress continuous.
function positionNow(p: Playback) {
  return p.isPlaying ? Math.min(DURATION, p.position + (Date.now() - p.observedAt) / 1000) : p.position;
}

export default function Media() {
  const [playback, setPlayback] = useState<Playback>(() => ({ track: 0, position: 30, observedAt: Date.now(), isPlaying: true }));
  const skip = (delta: number) =>
    setPlayback((p) => ({ ...p, track: (p.track + delta + TRACKS.length) % TRACKS.length, position: 0, observedAt: Date.now() }));
  const track = TRACKS[playback.track];

  return (
    <Widget.Media
      isLoading={false}
      actions={<CardActions card="media" />}
      media={{
        title: track.title,
        artist: track.artist,
        artwork: "artwork.png",
        duration: DURATION,
        position: playback.position,
        observedAt: playback.observedAt,
        isPlaying: playback.isPlaying,
        appIcon: Icon.Music,
      }}
      onTogglePlayback={() => setPlayback((p) => ({ ...p, position: positionNow(p), observedAt: Date.now(), isPlaying: !p.isPlaying }))}
      onNext={() => skip(1)}
      onPrevious={() => skip(-1)}
    >
      <Widget.EmptyState title="Nothing playing" subtitle="Never shown by this fixture" />
    </Widget.Media>
  );
}
