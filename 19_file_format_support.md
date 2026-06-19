# File Format Support Matrix

Aicut leverages FFmpeg to support a massive array of file formats, achieving parity with and exceeding standard commercial NLEs.

## Video Import
| Format / Container | Codecs Supported | Hardware Decode |
|--------------------|------------------|-----------------|
| MP4, MOV | H.264, H.265 (HEVC), ProRes, MPEG-4 | Yes (VA-API/NVDEC) |
| MKV, WebM | H.264, H.265, VP8, VP9, AV1 | Yes |
| AVI | DivX, Xvid, Motion JPEG | No |
| MXF | DNxHD, DNxHR, XAVC | No |
| TS, M2TS | MPEG-2, H.264 | Yes |

## Audio Import
| Format | Codecs Supported |
|--------|------------------|
| MP3 | MPEG Audio Layer III |
| WAV | PCM (16/24/32-bit), ADPCM |
| FLAC | Free Lossless Audio Codec |
| M4A, AAC | Advanced Audio Coding |
| OGG | Vorbis, Opus |

## Image Import
| Format | Notes |
|--------|-------|
| JPG, JPEG | Standard |
| PNG | With Alpha channel support |
| WEBP | Animated and static |
| GIF | Animated |
| SVG | Vector graphics (rasterized on import) |

## Export Formats
| Preset | Container | Video Codec | Audio Codec | HW Encode |
|--------|-----------|-------------|-------------|-----------|
| Standard MP4 | `.mp4` | H.264 / H.265 | AAC | Yes |
| Web Optimized | `.webm` | VP9 / AV1 | Opus | Partial |
| High Quality | `.mov` | ProRes 422 | PCM | No |
| Audio Only | `.mp3` | (None) | MP3 / WAV | N/A |
| Animated GIF | `.gif` | GIF | (None) | No |
