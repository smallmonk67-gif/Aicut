# Architecture Roadmap

Aicut is designed with a modern, modular C++20 architecture, relying on Qt6 for the frontend and FFmpeg/Vulkan for the backend.

## Dependency Graph & 14 Modules

```mermaid
graph TD
    UI[1. UI Layer - Qt6/QML] --> WM[2. Workspace Manager]
    UI --> TE[3. Timeline Engine]
    UI --> RE[4. Rendering Engine]
    
    WM --> DB[13. Database Layer]
    TE --> DB
    
    TE --> AE[8. Audio Engine]
    TE --> TXT[9. Text Engine]
    
    RE --> PE[5. Playback Engine]
    RE --> EE[7. Effects Engine]
    
    PE --> AM[6. Asset Manager]
    EE --> AM
    
    AM --> DB
    AM --> CS[11. Cloud Sync Layer]
    
    TXT --> AI[10. AI Service Layer]
    EE --> AI
    AE --> AI
    
    UI --> EXP[12. Export Engine]
    EXP --> RE
    EXP --> AE
    
    UI --> PLG[14. Plugin Framework]
    PLG --> EE
    PLG --> AI
```

## Module Descriptions

1. **UI Layer (Qt6/QML)**: The frontend, handling rendering of the GUI at 60FPS. QML ensures a fluid, hardware-accelerated interface.
2. **Workspace Manager**: Manages panel sizes, layouts, and window states.
3. **Timeline Engine**: The core business logic for the NLE. Handles track math, magnet logic, snapping, and undo/redo stacks.
4. **Rendering Engine**: A Vulkan-based compositing engine. Takes video frames, applies shaders (effects, transitions), and outputs to the Qt window.
5. **Playback Engine**: Wraps FFmpeg/libavcodec. Handles hardware decoding (VA-API), frame buffering, and seeking.
6. **Asset Manager**: Manages the media library, proxy generation queue, and caching.
7. **Effects Engine**: Manages GLSL/Vulkan shaders for video effects and transitions.
8. **Audio Engine**: Interfaces with PipeWire. Handles mixing, volume automation, and audio effects.
9. **Text Engine**: Renders rich text, handles SRT parsing, and title animations.
10. **AI Service Layer**: Wraps ONNX Runtime for local ML models (Whisper, background removal).
11. **Cloud Sync Layer**: Optional module for syncing assets to Google Drive/Nextcloud.
12. **Export Engine**: FFmpeg muxing and hardware encoding (NVENC, VA-API) engine.
13. **Database Layer**: SQLite backend storing project state, timelines, and asset metadata.
14. **Plugin Framework**: Sandboxed execution environment (WASM or Flatpak-based) for third-party extensions.
