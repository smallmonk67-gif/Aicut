#include "FFmpegDecoder.h"
#include <QDebug>

namespace aicut::render {

FFmpegDecoder::FFmpegDecoder(std::shared_ptr<FrameBufferManager> bufferManager, QObject* parent)
    : QThread(parent), m_bufferManager(std::move(bufferManager)) {
}

FFmpegDecoder::~FFmpegDecoder() {
    close();
}

bool FFmpegDecoder::openFile(const QString& filePath) {
    if (avformat_open_input(&m_formatCtx, filePath.toUtf8().constData(), nullptr, nullptr) < 0) {
        qWarning() << "Failed to open video file:" << filePath;
        return false;
    }

    if (avformat_find_stream_info(m_formatCtx, nullptr) < 0) {
        qWarning() << "Failed to retrieve stream info";
        return false;
    }

    const AVCodec* codec = nullptr;
    m_videoStreamIndex = av_find_best_stream(m_formatCtx, AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
    
    if (m_videoStreamIndex < 0) {
        qWarning() << "No video stream found";
        return false;
    }

    m_codecCtx = avcodec_alloc_context3(codec);
    if (!m_codecCtx) {
        qWarning() << "Failed to allocate codec context";
        return false;
    }

    avcodec_parameters_to_context(m_codecCtx, m_formatCtx->streams[m_videoStreamIndex]->codecpar);

    // Try initializing hardware decoding (VA-API scaffolding)
    initHardwareDecoder();

    if (avcodec_open2(m_codecCtx, codec, nullptr) < 0) {
        qWarning() << "Failed to open codec";
        return false;
    }

    qInfo() << "Successfully opened file:" << filePath << "with codec:" << codec->name;
    return true;
}

bool FFmpegDecoder::initHardwareDecoder() {
    // Scaffold for VA-API initialization
    // For a robust implementation, we check available hw configs, but here we just try vaapi
    if (av_hwdevice_ctx_create(&m_hwDeviceCtx, AV_HWDEVICE_TYPE_VAAPI, nullptr, nullptr, 0) < 0) {
        qWarning() << "Failed to create VA-API hardware device context, falling back to software";
        return false;
    }
    m_codecCtx->hw_device_ctx = av_buffer_ref(m_hwDeviceCtx);
    qInfo() << "VA-API hardware decoding initialized";
    return true;
}

void FFmpegDecoder::close() {
    m_abort = true;
    m_playing = false;
    
    if (isRunning()) {
        wait();
    }

    if (m_codecCtx) {
        avcodec_free_context(&m_codecCtx);
    }
    if (m_formatCtx) {
        avformat_close_input(&m_formatCtx);
    }
    if (m_hwDeviceCtx) {
        av_buffer_unref(&m_hwDeviceCtx);
    }
}

void FFmpegDecoder::play() {
    m_playing = true;
    if (!isRunning()) {
        m_abort = false;
        start();
    }
}

void FFmpegDecoder::pause() {
    m_playing = false;
}

void FFmpegDecoder::seek(int64_t timestamp_ms) {
    if (!m_formatCtx || m_videoStreamIndex < 0) return;
    
    AVStream* stream = m_formatCtx->streams[m_videoStreamIndex];
    int64_t seek_target = av_rescale_q(timestamp_ms, (AVRational){1, 1000}, stream->time_base);
    
    av_seek_frame(m_formatCtx, m_videoStreamIndex, seek_target, AVSEEK_FLAG_BACKWARD);
    avcodec_flush_buffers(m_codecCtx);
    
    m_bufferManager->clear();
}

void FFmpegDecoder::run() {
    AVPacket* packet = av_packet_alloc();
    AVFrame* frame = av_frame_alloc();
    AVFrame* sw_frame = av_frame_alloc();

    while (!m_abort) {
        if (!m_playing || m_bufferManager->isFull()) {
            QThread::msleep(10);
            continue;
        }

        if (av_read_frame(m_formatCtx, packet) >= 0) {
            if (packet->stream_index == m_videoStreamIndex) {
                if (avcodec_send_packet(m_codecCtx, packet) == 0) {
                    while (avcodec_receive_frame(m_codecCtx, frame) == 0) {
                        AVFrame* out_frame = av_frame_alloc();
                        
                        // Handle hardware frame transfer
                        if (frame->format == m_codecCtx->pix_fmt && m_hwDeviceCtx) {
                            if (av_hwframe_transfer_data(sw_frame, frame, 0) >= 0) {
                                av_frame_ref(out_frame, sw_frame);
                            } else {
                                av_frame_free(&out_frame);
                            }
                        } else {
                            av_frame_ref(out_frame, frame);
                        }
                        
                        if (out_frame && out_frame->buf[0]) {
                            m_bufferManager->pushFrame(out_frame);
                        } else {
                            av_frame_free(&out_frame);
                        }
                    }
                }
            }
            av_packet_unref(packet);
        } else {
            // EOF reached
            m_playing = false;
        }
    }

    av_frame_free(&sw_frame);
    av_frame_free(&frame);
    av_packet_free(&packet);
}

} // namespace aicut::render
