# Testing Strategy

To ensure zero-retraining parity and absolute stability on Linux, Aicut employs a multi-tiered testing strategy.

## 1. Unit Testing (Target: 90% Coverage)
- **Framework**: Google Test (gtest) / Qt Test.
- **Scope**: Timeline math, timeline magnet logic, clipping boundaries, Database serialization, Audio mixing algorithms.
- **CI/CD**: Run on every commit via GitHub Actions / GitLab CI.

## 2. Integration Testing
- **Framework**: Qt Test for headless UI testing.
- **Scope**: Testing the communication between the UI layer and the Timeline Engine. E.g., simulating a split command (`Ctrl+E`) and verifying the DB creates a new clip and the UI updates.
- **FFmpeg Integration**: Verifying frame-accurate seeking and decoding against a suite of test video files (H264, HEVC, ProRes).

## 3. Parity Validation (With CapCut Users)
- **Methodology**: Beta builds distributed to a closed group of existing CapCut Desktop users.
- **Tasks**: Users are given raw footage and asked to replicate a specific edit (e.g., a TikTok vlog with captions, transitions, and B-roll).
- **Metrics**: Time taken, number of times they had to search for a tool, subjective feedback on "feel" (especially magnet timeline and snapping).

## 4. Performance & Latency Testing
- **UI Latency**: Monitored using Qt's internal profiling tools. Must remain < 16ms to maintain 60 FPS.
- **Playback Latency**: Measuring the time from pressing `Space` to the audio/video starting. Target: < 50ms.
- **Export Benchmarking**: Automated scripts exporting a standard 1-minute 4K project using VA-API vs CPU encoding to ensure >2x real-time performance.

## 5. Linux Compatibility Matrix
- **Distros**: Ubuntu 24.04, Fedora 40, Arch Linux.
- **Display Servers**: Wayland (Primary), X11 (Fallback).
- **Audio**: PipeWire (Primary), PulseAudio (Legacy).
- **GPUs**: Intel Arc/Iris, AMD Radeon (Mesa), NVIDIA (Proprietary).
