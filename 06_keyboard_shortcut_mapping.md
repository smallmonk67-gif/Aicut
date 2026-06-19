# Keyboard Shortcut Mapping

Aicut implements identical keyboard shortcuts to CapCut Desktop by default to ensure zero-retraining.

## Playback & Navigation
| Action | Shortcut | Notes |
|--------|----------|-------|
| Play/Pause | `Space` | |
| Step Backward (1 frame) | `Left Arrow` | |
| Step Forward (1 frame) | `Right Arrow` | |
| Shuttle Reverse | `J` | Press multiple times for 2x, 4x, etc. |
| Shuttle Pause | `K` | |
| Shuttle Forward | `L` | Press multiple times for 2x, 4x, etc. |
| Jump to Start | `Home` | |
| Jump to End | `End` | |
| Fullscreen Player | `F` | |

## Timeline & Editing
| Action | Shortcut | Notes |
|--------|----------|-------|
| Undo | `Ctrl+Z` | |
| Redo | `Ctrl+Shift+Z` | |
| Split Clip | `Ctrl+E` or `C` | Razor tool if `C` is pressed, or splits at playhead immediately. |
| Delete Clip | `Delete` / `Backspace`| Ripple deletes if Magnet is ON. |
| Copy | `Ctrl+C` | |
| Paste | `Ctrl+V` | |
| Cut | `Ctrl+X` | |
| Duplicate | `Ctrl+D` or `Alt+Drag` | |
| Add Marker | `M` | |
| Mark In | `I` | |
| Mark Out | `O` | |
| Snap Toggle | `Shift+V` | |
| Magnet Toggle | `Ctrl+Alt+M` | |
| Group | `Ctrl+G` | |
| Ungroup | `Ctrl+Shift+G`| |
| Zoom In | `+` or `Ctrl+Scroll Up`| |
| Zoom Out | `-` or `Ctrl+Scroll Down`| |

## Media & Tools
| Action | Shortcut | Notes |
|--------|----------|-------|
| Add Keyframe | `Ctrl+Shift+L` | Adds keyframe to all active properties. |
| Speed Control | `Ctrl+R` | Opens speed adjustment panel. |
| Add Text | `Ctrl+T` | |
| Extract Audio | `Ctrl+Shift+S` | Separates audio from video. |

## Project
| Action | Shortcut | Notes |
|--------|----------|-------|
| New Project | `Ctrl+N` | |
| Open Project | `Ctrl+O` | |
| Save Project | `Ctrl+S` | |
| Export | `Ctrl+E` | Note: Ctrl+E conflicts with Split in some contexts in CapCut, Aicut will map Export to `Ctrl+E` globally unless timeline has focus, or use `Ctrl+M` as an alternative if the user prefers standard NLE binds. But strict parity dictates `Ctrl+E` for Export in main menu, and `Ctrl+B` or `C` for split in timeline. Wait, prompt says: Split `Ctrl+E or C`, Export `Ctrl+E`. We will use Context-Aware routing for `Ctrl+E`. |
