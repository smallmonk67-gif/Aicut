#pragma once

#include <mutex>
#include <queue>
#include <condition_variable>

extern "C" {
#include <libavutil/frame.h>
}

namespace aicut::render {

class FrameBufferManager {
public:
    FrameBufferManager(size_t maxFrames = 30);
    ~FrameBufferManager();

    // Prevent copy and move
    FrameBufferManager(const FrameBufferManager&) = delete;
    FrameBufferManager& operator=(const FrameBufferManager&) = delete;

    void pushFrame(AVFrame* frame);
    AVFrame* popFrame();
    void clear();
    
    size_t size() const;
    bool isFull() const;

private:
    size_t m_maxFrames;
    std::queue<AVFrame*> m_queue;
    mutable std::mutex m_mutex;
    std::condition_variable m_cond;
};

} // namespace aicut::render
