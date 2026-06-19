# Database Schema

Aicut uses SQLite to store project metadata, the timeline state, and asset library information. This ensures fast saves, undo/redo capabilities, and a single `.aicut` project file.

## Schema Overview

### 1. `projects`
Stores high-level project metadata.
- `id` (INTEGER PRIMARY KEY)
- `name` (TEXT)
- `created_at` (DATETIME)
- `updated_at` (DATETIME)
- `resolution_w` (INTEGER)
- `resolution_h` (INTEGER)
- `framerate` (REAL)
- `color_space` (TEXT)

### 2. `assets`
Stores all imported media files.
- `id` (INTEGER PRIMARY KEY)
- `project_id` (INTEGER, FK)
- `type` (TEXT: video, audio, image)
- `file_path` (TEXT)
- `proxy_path` (TEXT)
- `duration_ms` (INTEGER)
- `width` (INTEGER)
- `height` (INTEGER)
- `has_proxy` (BOOLEAN)

### 3. `tracks`
Stores timeline tracks.
- `id` (INTEGER PRIMARY KEY)
- `project_id` (INTEGER, FK)
- `type` (TEXT: main_video, overlay_video, audio, text)
- `z_index` (INTEGER)
- `is_locked` (BOOLEAN)
- `is_muted` (BOOLEAN)
- `is_hidden` (BOOLEAN)

### 4. `clips`
Stores individual clips on the timeline.
- `id` (INTEGER PRIMARY KEY)
- `track_id` (INTEGER, FK)
- `asset_id` (INTEGER, FK)
- `start_time_ms` (INTEGER) - Position on timeline
- `duration_ms` (INTEGER) - Length on timeline
- `trim_in_ms` (INTEGER) - Offset in the source asset
- `speed` (REAL)

### 5. `properties`
Stores adjustments and effects applied to clips (Key-Value).
- `id` (INTEGER PRIMARY KEY)
- `clip_id` (INTEGER, FK)
- `property_key` (TEXT) - e.g., 'transform.scale', 'color.contrast'
- `property_value` (TEXT) - JSON string of value or keyframes

### 6. `history_stack`
Stores undo/redo actions.
- `id` (INTEGER PRIMARY KEY)
- `project_id` (INTEGER, FK)
- `action_type` (TEXT)
- `serialized_state` (BLOB)
- `timestamp` (DATETIME)
