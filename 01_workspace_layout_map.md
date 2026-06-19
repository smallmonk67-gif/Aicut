# Workspace Layout Map

## Overview
Aicut's workspace is based on a strict 4-panel paradigm designed to replicate the CapCut Desktop (2025-2026) layout. This ensures pixel-for-pixel structural parity and muscle memory retention.

## Main Grid Layout
The application window is divided into three primary horizontal sections, which are then split vertically:

### 1. Top Section (Height: ~55% of window)
Divided into three vertical columns:
- **Left Panel (Media Library)**: 30% width. Contains the 8 main tool tabs, search, and resource trees.
- **Center Panel (Player/Preview)**: 45% width. Contains the video preview, timecode, and playback controls.
- **Right Panel (Adjustments)**: 25% width. Dynamic properties inspector that changes based on timeline selection.

### 2. Center Divider (Height: ~3% or 24px)
A resizable horizontal sash separating the Top Section and the Bottom Section. Contains no active tools, simply providing structural separation.

### 3. Bottom Section (Height: ~42% of window)
- **Timeline**: 100% width. Spans the entire bottom area, containing track headers on the left (15% width) and the timeline canvas on the right (85% width).

## Proportions & Constraints
- **Minimum Window Size**: 1280x720 (UI scaled to fit).
- **Responsive Behavior**: 
  - Media Library maintains a fixed minimum width of 320px.
  - Adjustments Panel maintains a fixed minimum width of 280px.
  - Player dynamically scales keeping 16:9 aspect ratio wherever possible.
  - Timeline grows vertically if the window is maximized.

## Global Header Bar (Height: 40px)
- **Left**: Home button, Project Name (editable inline), Menu (File, Edit, etc. on Linux, optional hamburger menu).
- **Center**: Layout preset selector (Default, Audio, Color).
- **Right**: Export Button (CapCut Aqua #00d4ff), User Profile (if cloud enabled), Window Controls (Wayland/X11 native).
