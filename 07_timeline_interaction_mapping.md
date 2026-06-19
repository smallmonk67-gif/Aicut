# Timeline Interaction Mapping

Aicut's timeline is designed around a magnetic, track-based paradigm, heavily optimized for creator workflows.

## 1. Magnet Logic (Main Track)
- **Default State**: ON.
- **Behavior**: Clips on the Main Video Track automatically snap to adjacent clips. No gaps are allowed. 
- **Ripple Effect**: When a clip on the main track is deleted, trimmed, or moved, all subsequent clips (and linked overlay/audio clips) ripple backward/forward automatically.
- **Toggle**: `Ctrl+Alt+M` or the Magnet icon. If OFF, the timeline behaves like a traditional NLE (allows gaps, overwrite mode).

## 2. Snapping Behavior
- **Default State**: ON.
- **Tolerance**: 10ms (roughly 0.5 to 1 frame depending on framerate).
- **Snap Targets**: 
  - Playhead position.
  - Clip beginnings and ends (all tracks).
  - Markers.
  - 1-second ticks on the ruler (when zoomed out).
- **Visual Feedback**: A vertical light-blue alignment line appears when snapped.
- **Toggle**: `Shift+V` or the Snapping icon.

## 3. Clip Interactions
- **Selection**: Aqua outline (`#00d4ff`) around the selected clip.
- **Hover**: Cursor changes to bracket (`[ ` or ` ]`) at clip edges for trimming.
- **Trimming**: Dragging an edge trims the clip. A real-time preview of the duration is shown in a small tooltip. If Magnet is ON, it ripples the main track.
- **Splitting**: Pressing `Ctrl+E` splits the selected clip(s) at the playhead. If no clip is selected, it splits the main track clip.
- **Alt+Drag**: Duplicates the clip and drops it at the cursor position.

## 4. Overlay & Linked Tracks
- **Overlays**: Any video/image placed *above* the main track. They do not have magnet behavior.
- **Linking**: Overlay clips and audio tracks are "linked" to the main track clip directly below their starting point. If the main track clip moves, the linked overlays move with it. A visual grey line indicates the link.
- **Audio Extraction**: If audio is extracted, it drops to an audio track and is hard-linked to the original video clip.

## 5. Playhead & Ruler
- Clicking anywhere on the ruler jumps the playhead to that timecode.
- Dragging along the ruler scrubs the video (with real-time Player updates).
- The playhead is a solid red line spanning all tracks.

## 6. Keyframing (Diamond UI)
- Expanding a track or using the on-clip UI shows the keyframe diamond track.
- Click to add a keyframe, drag vertically to adjust value (e.g., volume line on audio clips).
