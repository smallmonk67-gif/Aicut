#include "FrameBufferManager.h"

namespace aicut::render {

FrameBufferManager::FrameBufferManager(size_t maxFrames) : m_maxFrames(maxFrames) {}

FrameBufferManager::~FrameBufferManager() {
    clear();
}

void FrameBufferManager::pushFrame(AVFrame* frame) {
    std::unique_lock<std::mutex> lock(m_mutex);
    m_cond.wait(lock, [this]() { return m_queue.size() < m_maxFrames; });
    
    m_queue.push(frame);
    m_cond.notify_one();
}

AVFrame* FrameBufferManager::popFrame() {
    std::unique_lock<std::mutex> lock(m_mutex);
    if (m_queue.empty()) {
        return nullptr; // non-blocking for now
    }
    
    AVFrame* frame = m_queue.front();
    m_queue.pop();
    m_cond.notify_one();
    
    return frame;
}

void FrameBufferManager::clear() {
    std::lock_guard<std::mutex> lock(m_mutex);
    while (!m_queue.empty()) {
        AVFrame* frame = m_queue.front();
        av_frame_free(&frame);
        m_queue.pop();
    }
    m_cond.notify_all();
}

size_t FrameBufferManager::size() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_queue.size();
}

bool FrameBufferManager::isFull() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_queue.size() >= m_maxFrames;
}

} // namespace aicut::render
