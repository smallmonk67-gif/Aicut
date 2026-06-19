# Colour Management

To support professional workflows while keeping the UI accessible, Aicut implements a robust color management pipeline.

## 1. Internal Color Space
- **Working Space**: Linear RGB for all compositing and effects math to ensure accurate blending and lighting operations.
- **Precision**: 16-bit float per channel (FP16) or 8-bit depending on project settings and performance constraints.

## 2. HDR Support
- **Input**: Decoding of PQ (Perceptual Quantizer) and HLG (Hybrid Log-Gamma) footage (e.g., iPhone HDR videos).
- **Tone Mapping**: Automatic tone mapping of HDR footage to SDR for standard displays using standardized algorithms (e.g., BT.2446a).
- **Output**: Exporting HDR requires setting the correct color metadata in FFmpeg (color primaries, transfer characteristics, matrix coefficients).

## 3. Color Grading Tools
- **Basic Correction**: Exposure, Contrast, Saturation, Temperature, Tint, Highlights, Shadows.
- **Advanced Tools**: RGB Curves, HSL (Hue, Saturation, Luminance) secondary color correction.
- **LUTs**: Native support for importing `.cube`, `.3dl`, and `.mga` (CapCut proprietary, if decodable) 3D Lookup Tables.

## 4. Display Color Management
- **ICC Profiles**: Aicut queries Wayland/X11 for the monitor's ICC profile and applies an output transform so the preview matches the user's calibrated display.
- **Safe Colors**: Option to toggle a "Broadcast Safe" gamut clamp to ensure colors stay within Rec.709 limits.
