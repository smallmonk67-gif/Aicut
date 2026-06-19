# Accessibility Audit

Aicut is designed to be accessible to all users, adhering to modern UI accessibility standards while maintaining the required NLE layout.

## 1. Keyboard Navigation
- **Focus Rings**: A visible outline (CapCut Aqua) appears around focused elements when navigating via the `Tab` key.
- **Full Keyboard Control**: Every action available via mouse (except complex timeline dragging) must have an assignable keyboard shortcut.
- **Menu Bar**: Fully navigable via `Alt` keys (e.g., `Alt+F` for File).

## 2. Screen Reader Support
- **Qt Accessibility**: Utilizing the `QAccessible` framework, all UI elements (buttons, sliders, text fields) expose their state, role, and name to Linux screen readers like Orca via AT-SPI2.
- **Timeline Reading**: When the playhead moves, the screen reader can optionally announce the timecode or the names of clips under the playhead.

## 3. Visual Accessibility
- **High Contrast**: The default dark theme uses `#1e1e1e` backgrounds with `#ffffff` text, exceeding WCAG AA contrast ratio requirements.
- **Color Blindness**: 
  - UI state (like selection or errors) is never indicated by color alone. E.g., a selected clip has an aqua border *and* a different background shade.
  - Optional color-blind filters in the Settings to adjust the UI palette.
- **UI Scaling**: Fully responsive. Users can increase the font size and UI scale without breaking the 4-panel layout.

## 4. Audio Accessibility
- **Auto Captions**: Built-in Whisper model allows deaf or hard-of-hearing users to easily generate subtitles for their content or visualize spoken words on the timeline.
- **Visual Audio Meters**: Clear visual representation of audio levels.
