#include "Track.h"
#include <algorithm>

namespace aicut::timeline {

Track::Track(int id, bool isMainTrack, QObject* parent) 
    : QObject(parent), m_id(id), m_isMainTrack(isMainTrack) {}

int Track::id() const { return m_id; }
bool Track::isMainTrack() const { return m_isMainTrack; }

Clip* Track::addClip(int durationMs) {
    Clip* clip = new Clip(m_nextClipId++, this);
    clip->setDurationMs(durationMs);
    
    // Default placement at the end
    if (!m_clips.isEmpty()) {
        Clip* last = m_clips.last();
        clip->setStartTimeMs(last->startTimeMs() + last->durationMs());
    } else {
        clip->setStartTimeMs(0);
    }

    m_clips.append(clip);
    emit clipAdded(clip);
    
    if (m_isMainTrack) {
        applyMagnetLogic();
    }
    return clip;
}

void Track::removeClip(Clip* clip) {
    if (m_clips.removeOne(clip)) {
        emit clipRemoved(clip);
        clip->deleteLater();
        if (m_isMainTrack) {
            applyMagnetLogic();
        }
    }
}

const QList<Clip*>& Track::clips() const {
    return m_clips;
}

void Track::sortClips() {
    std::sort(m_clips.begin(), m_clips.end(), [](Clip* a, Clip* b) {
        return a->startTimeMs() < b->startTimeMs();
    });
}

void Track::applyMagnetLogic() {
    if (!m_isMainTrack || m_clips.isEmpty()) return;

    sortClips();
    int currentTime = 0;
    
    for (Clip* clip : m_clips) {
        if (clip->startTimeMs() != currentTime) {
            clip->setStartTimeMs(currentTime);
        }
        currentTime += clip->durationMs();
    }
    
    emit trackUpdated();
}

} // namespace aicut::timeline
