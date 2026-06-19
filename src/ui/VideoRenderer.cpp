#include "VideoRenderer.h"
#include <QPainter>
#include <QDebug>

extern "C" {
#include <libavutil/imgutils.h>
#include <libswscale/swscale.h>
}

namespace aicut::ui {

VideoRenderer::VideoRenderer(QQuickItem* parent)
    : QQuickPaintedItem(parent),
      m_bufferManager(std::make_shared<render::FrameBufferManager>()),
      m_decoder(std::make_unique<render::FFmpegDecoder>(m_bufferManager))
{
    // Render at roughly 60fps
    m_timerId = startTimer(1000 / 60);
}

VideoRenderer::~VideoRenderer() {
    if (m_timerId != 0) {
        killTimer(m_timerId);
    }
}

void VideoRenderer::loadVideo(const QString& filePath) {
    m_decoder->openFile(filePath);
}

void VideoRenderer::play() {
    m_decoder->play();
}

void VideoRenderer::pause() {
    m_decoder->pause();
}

void VideoRenderer::paint(QPainter* painter) {
    if (!m_currentImage.isNull()) {
        // Draw the image scaled to the item's size
        painter->drawImage(boundingRect(), m_currentImage);
    } else {
        painter->fillRect(boundingRect(), Qt::black);
    }
}

void VideoRenderer::timerEvent(QTimerEvent* event) {
    if (event->timerId() == m_timerId) {
        AVFrame* frame = m_bufferManager->popFrame();
        if (frame) {
            // Very basic conversion scaffold (AVFrame to QImage). 
            // In a real Vulkan pipeline, we would upload to VkImage.
            
            // For CPU fallback/scaffold testing, assuming frame is YUV420P:
            if (frame->width > 0 && frame->height > 0) {
                SwsContext* swsCtx = sws_getContext(
                    frame->width, frame->height, static_cast<AVPixelFormat>(frame->format),
                    frame->width, frame->height, AV_PIX_FMT_RGB24,
                    SWS_BILINEAR, nullptr, nullptr, nullptr
                );
                
                if (swsCtx) {
                    QImage img(frame->width, frame->height, QImage::Format_RGB888);
                    uint8_t* dest[4] = { img.bits(), nullptr, nullptr, nullptr };
                    int destLinesize[4] = { static_cast<int>(img.bytesPerLine()), 0, 0, 0 };
                    
                    sws_scale(swsCtx, frame->data, frame->linesize, 0, frame->height, dest, destLinesize);
                    sws_freeContext(swsCtx);
                    
                    m_currentImage = img.copy();
                    update(); // Trigger repaint
                }
            }
            av_frame_free(&frame);
        }
    }
}

} // namespace aicut::ui
