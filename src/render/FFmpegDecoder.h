#pragma once

#include <QString>
#include <QThread>
#include <atomic>
#include <memory>

extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
}

#include "FrameBufferManager.h"

namespace aicut::render {

class FFmpegDecoder : public QThread {
    Q_OBJECT
public:
    FFmpegDecoder(std::shared_ptr<FrameBufferManager> bufferManager, QObject* parent = nullptr);
    ~FFmpegDecoder() override;

    bool openFile(const QString& filePath);
    void close();
    
    void play();
    void pause();
    void seek(int64_t timestamp_ms);

protected:
    void run() override;

private:
    bool initHardwareDecoder();

    std::shared_ptr<FrameBufferManager> m_bufferManager;
    
    AVFormatContext* m_formatCtx = nullptr;
    AVCodecContext* m_codecCtx = nullptr;
    int m_videoStreamIndex = -1;
    AVBufferRef* m_hwDeviceCtx = nullptr;
    
    std::atomic<bool> m_playing{false};
    std::atomic<bool> m_abort{false};
};

} // namespace aicut::render
