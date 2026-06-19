# Feature Parity Matrix

This matrix evaluates Aicut's planned feature set against CapCut Desktop (2025-2026).

| Feature | CapCut Behavior | Aicut Implementation | Status | Deviation | Priority |
|---------|-----------------|----------------------|--------|-----------|----------|
| **UI Layout** | 4-panel fixed | Qt6 Quick/QML identical layout | Planned | None | P0 |
| **Magnet Timeline** | Auto-ripple main track | Custom QML/C++ track engine | Planned | None | P0 |
| **Proxy Generation**| Limited to high-res | Forced/custom proxy for *all* resolutions | Planned | **Major (Enhancement)** | P1 |
| **Auto Captions** | Cloud-based | Local Whisper ONNX model | Planned | Minor (Local by default) | P1 |
| **Export/Render** | CPU/GPU (NVENC/AMF) | Vulkan/VA-API/NVENC via FFmpeg | Planned | None | P0 |
| **Keyframing** | Diamond UI, all properties | Qt property animation framework | Planned | None | P1 |
| **Audio Effects** | Cloud/Local filters | PipeWire + LV2 / SoX local | Planned | Minor (Different backend) | P2 |
| **Transitions** | Drag and drop handles | GLSL/Vulkan shader transitions | Planned | None | P1 |
| **Video Effects** | Proprietary shaders | Ported GLSL shaders | Planned | None | P2 |
| **Color Grading** | HSL, Curves, LUTs | Custom Vulkan color pipeline | Planned | None | P1 |
| **AI Cutout** | Cloud/Local ML | Local MediaPipe/ONNX segmentation | Planned | Minor | P2 |
| **Asset Library** | Cloud synced | Local / Optional Cloud (libsecret) | Planned | Major (Offline first) | P0 |
| **Shortcuts** | Fixed/Customizable | Identical defaults, fully customizable | Planned | None | P0 |
| **Hardware Accel**| OS Native | Linux VA-API, Vulkan Video, DRM Prime | Planned | Major (Linux specific) | P0 |

*Priority Scale: P0 (Core/Blocker), P1 (Essential), P2 (Enhancement), P3 (Nice to have).*
