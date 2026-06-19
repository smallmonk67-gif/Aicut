# Audio Subsystem

Aicut relies on PipeWire as its primary audio backend on Linux, providing low-latency, sample-accurate audio routing.

## 1. Architecture
- **Backend**: PipeWire (native), with ALSA/PulseAudio fallback if unavailable.
- **Internal Processing**: All audio is internally resampled to the project sample rate (default 48kHz) using `libsoxr` for high-quality conversion.
- **Bit Depth**: Internal processing is done using 32-bit floating-point math to prevent clipping during mixing and effect application.

## 2. Sync & Latency
- **A/V Sync**: Audio serves as the master clock during playback. Video frames are dropped or duplicated to maintain sync with the audio hardware buffer.
- **Sample-Accurate Editing**: While the timeline UI snaps to video frames, the underlying engine allows audio to be slipped and trimmed at the sub-frame (sample) level.

## 3. Effects Chain
Audio effects are processed in real-time.
- **Supported Formats**: Internal DSP algorithms, LV2 plugin support.
- **Standard Effects**:
  - Volume/Gain
  - Fade In/Out
  - 10-Band Graphic EQ
  - Compressor & Limiter
  - Noise Reduction (AI-based or spectral subtraction)
  - Reverb, Echo, Pitch Shift.

## 4. Automation
- **Volume Keyframing**: Users can add keyframes directly on the audio clip's waveform in the timeline. The audio engine interpolates these values linearly.

## 5. Meters & Output
- **UI Meters**: The Player panel features a peak meter (scaling up to 0dB, turning red when clipping occurs).
- **Loudness Normalization**: Support for analyzing and normalizing clips to EBU R128 standards (-23 LUFS) or standard peak normalization.
