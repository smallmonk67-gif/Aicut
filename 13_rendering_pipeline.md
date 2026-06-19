# Rendering Pipeline

Aicut utilizes a modern, zero-copy (where possible) GPU rendering pipeline using Vulkan, achieving high frame rates and low latency.

## Pipeline Overview

### 1. Frame Decoding
- **Source**: FFmpeg `libavcodec`.
- **Hardware Acceleration**: VA-API (Intel/AMD), NVDEC (NVIDIA).
- **Output**: Hardware frames (e.g., `AV_PIX_FMT_VAAPI`).
- **Interop**: Frames are mapped to Vulkan `VkImage` using DRM Prime (`VK_EXT_image_drm_format_modifier`) to avoid CPU readback.

### 2. Compositing Engine
- **Z-Ordering**: The timeline determines the Z-order of clips (Main track at bottom, overlays on top).
- **Shaders**: Each clip is rendered onto a Vulkan framebuffer using a textured quad.
- **Transformations**: Position, scale, and rotation are applied via a Model-View-Projection (MVP) matrix in the vertex shader.

### 3. Effects & Filtering
- **Compute Shaders**: Heavy effects (e.g., Blur, Noise) are processed via Vulkan Compute Shaders.
- **Color Pipeline**:
  - Convert YUV to linear RGB.
  - Apply basic color correction (Brightness, Contrast).
  - Apply 3D LUTs (Color Lookup Tables).
  - Convert to output color space (e.g., sRGB or Rec.2020 for HDR).

### 4. UI Overlay & Presentation
- **Qt Quick**: The UI is rendered by Qt's Vulkan rendering backend (`QSGRendererInterface::Vulkan`).
- **Integration**: The composited video frame is wrapped in a `QQuickItem` (via `QQuickVulkanImageProvider` or `QQuickFramebufferObject`) and drawn seamlessly within the Player panel.

### 5. Render Cache & Buffer Management
- Pre-rendering is triggered when the playhead approaches heavy effect sections.
- Rendered frames are cached in VRAM/RAM (managed by the Memory Budget limits).
