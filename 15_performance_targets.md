# Performance Targets

Aicut is engineered to be highly optimized for Linux, targeting professional-grade performance even on mid-range hardware.

## UI Latency & Fluidity
- **Target**: 60 FPS UI rendering (16.6ms per frame).
- **Responsiveness**: Button clicks, timeline scrubbing, and drag-and-drop operations must provide visual feedback in < 30ms.
- **Animations**: Standardized 150-300ms ease-in-out curves for panel transitions. No UI thread blocking; all heavy tasks (decoding, DB writes) run asynchronously.

## Playback Performance
- **1080p Playback**: 100% real-time (no frame drops) on any CPU from the last 8 years (no proxy required).
- **4K Playback**: Real-time using Hardware Decoding (VA-API/NVDEC). If hardware decoding is unavailable or maxed out, proxy generation is recommended.
- **8K Playback**: Playable using generated proxies (e.g., 1080p proxies).
- **Seek Time**: Playhead scrubbing must update the preview monitor in < 50ms.

## Export & Encoding
- **Hardware Encoding**: Target > 2x real-time for 4K H.264/H.265 using Intel QuickSync, AMD VCE, or NVIDIA NVENC.
- **Software Encoding**: Fallback to libx264/libx265, fully utilizing all available CPU threads.
- **Proxy Generation**: Transcoding to proxy formats (e.g., 720p intra-frame) must process at > 4x real-time in the background.

## Application Lifecycle
- **Startup Time**: < 3 seconds from launch to the Home Interface appearing.
- **Project Load Time**: < 2 seconds for a standard project with 100+ clips.
- **Shutdown**: Immediate. Project auto-saves on exit.

## Effect Rendering
- **Effect Preview**: Applying a filter or transition must render the preview frame in < 100ms.
- **Keyframe Updates**: Modifying a keyframe value must update the preview monitor in < 16.6ms (real-time scrubbing).
