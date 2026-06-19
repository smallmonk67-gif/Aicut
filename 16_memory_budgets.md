# Memory Budgets

Efficient memory management is critical for a smooth editing experience, especially when dealing with high-resolution media. Aicut implements strict memory budgeting to prevent Out-Of-Memory (OOM) errors and system lockups.

## 1. System Memory (RAM) Budget
- **Idle State**: < 500 MB.
- **Typical Load (1080p editing)**: ~2 GB.
- **Heavy Load (4K editing, multiple tracks)**: ~4 - 6 GB.
- **Cache Limit**: User-configurable via Preferences (Default: 2 GB for frame caching). If the limit is reached, older frames are evicted (LRU cache).

## 2. Video RAM (VRAM) Budget
- **Textures**: Video frames are uploaded to the GPU as Vulkan textures. 
- **Limits**: Aicut actively monitors available VRAM. If VRAM usage exceeds 80% of total capacity, the engine automatically:
  1. Reduces the resolution of cached preview frames.
  2. Aggressively unloads textures for clips not currently under the playhead.
  3. Switches to software decoding if DRM Prime buffers are exhausted.

## 3. Streaming & Caching Strategy
- **File I/O**: High-bitrate files are read asynchronously using `io_uring` to prevent UI thread blocking.
- **Audio Waveforms**: Pre-computed and cached to disk (`.pk` files) to avoid re-scanning large audio files upon project load.
- **Thumbnail Cache**: Timeline thumbnails are generated in a background thread and cached to SQLite to minimize disk I/O during rapid scrubbing.
- **Proxy Media**: Stored on disk. When proxy mode is active, Aicut only loads the proxy files into memory, drastically reducing RAM/VRAM footprints.
