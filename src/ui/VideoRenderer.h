#pragma once

#include <QQuickPaintedItem>
#include <QImage>
#include <memory>
#include "render/FrameBufferManager.h"
#include "render/FFmpegDecoder.h"

namespace aicut::ui {

class VideoRenderer : public QQuickPaintedItem {
    Q_OBJECT
public:
    VideoRenderer(QQuickItem* parent = nullptr);
    ~VideoRenderer() override;

    void paint(QPainter* painter) override;

    Q_INVOKABLE void loadVideo(const QString& filePath);
    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();

protected:
    void timerEvent(QTimerEvent* event) override;

private:
    std::shared_ptr<render::FrameBufferManager> m_bufferManager;
    std::unique_ptr<render::FFmpegDecoder> m_decoder;
    QImage m_currentImage;
    int m_timerId = 0;
};

} // namespace aicut::ui
