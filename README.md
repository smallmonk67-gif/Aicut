# Aicut - The Linux-Native NLE

Aicut is a professional, CapCut-compatible Non-Linear Editor designed exclusively for Linux. 
Built on C++20, Qt 6, FFmpeg, and Vulkan, Aicut prioritizes zero-latency editing, Wayland/X11 compatibility, and offline-first data privacy.

## Features (Scaffolded Architecture)
- **Database Engine**: SQLite-backed project persistence.
- **Playback Engine**: Asynchronous FFmpeg decoding with VA-API hardware acceleration scaffolding.
- **Timeline Engine**: Magnetic track shifting and multi-track snapping logic.
- **Effects System**: Vulkan rendering context for zero-copy GLSL shader integration.
- **Audio Engine**: PulseAudio/ALSA proxy hook with multi-track sample mixing.
- **Export Engine**: Asynchronous multiplexing loop with QML state binding.
- **UI Shell**: CapCut-parity layout using Qt Quick / QML modules.

## Prerequisites
- **CMake** 3.19+
- **Qt 6** (Core, Gui, Quick, Qml, Sql, Concurrent)
- **FFmpeg** (libavformat, libavcodec, libavutil, libswscale)
- **SQLite3**
- A C++20 compatible compiler (GCC 11+ or Clang 14+)

## Building the Project

```bash
# Clone the repository
# git clone https://github.com/aicut/aicut.git
# cd aicut

# Configure and build
cmake -S . -B build
cmake --build build

# Run the application
./build/aicut
```

## Directory Structure
- `src/core/`: SQLite Database and Singleton managers.
- `src/render/`: FFmpeg Decoder, Frame Buffer, and Vulkan Context.
- `src/timeline/`: Clip/Track logic and Magnet/Snapping engines.
- `src/effects/`: Shader registry and Effect mapping.
- `src/audio/`: Pulse/ALSA Mixer and Volume interpolation.
- `src/export/`: FFmpeg encoding loops and Job state.
- `src/ui/`: QML files and Qt Quick custom paints.
- `docs/`: Comprehensive architectural markdown documents.

## Design Philosophy
No ads. No telemetry. No mandatory cloud accounts. Just raw editing performance.
