#include "TimelineEngine.h"
#include <cmath>

namespace aicut::timeline {

TimelineEngine::TimelineEngine(QObject* parent) : QObject(parent) {
    // Create the main track by default
    m_tracks.append(new Track(1, true, this));
}

bool TimelineEngine::magnetEnabled() const { return m_magnetEnabled; }
void TimelineEngine::setMagnetEnabled(bool enabled) {
    if (m_magnetEnabled != enabled) {
        m_magnetEnabled = enabled;
        emit magnetEnabledChanged();
        
        if (m_magnetEnabled) {
            mainTrack()->applyMagnetLogic();
        }
    }
}

bool TimelineEngine::snappingEnabled() const { return m_snappingEnabled; }
void TimelineEngine::setSnappingEnabled(bool enabled) {
    if (m_snappingEnabled != enabled) {
        m_snappingEnabled = enabled;
        emit snappingEnabledChanged();
    }
}

Track* TimelineEngine::mainTrack() const {
    // Scaffold: assume first track is main
    return m_tracks.first();
}

int TimelineEngine::calculateSnapPosition(int requestedTimeMs) const {
    if (!m_snappingEnabled) {
        return requestedTimeMs;
    }

    int bestSnap = requestedTimeMs;
    int minDiff = SNAPPING_TOLERANCE_MS + 1;

    // Scan all clips on all tracks for snap points (edges)
    for (Track* track : m_tracks) {
        for (Clip* clip : track->clips()) {
            int startEdge = clip->startTimeMs();
            int endEdge = startEdge + clip->durationMs();

            if (std::abs(requestedTimeMs - startEdge) < minDiff) {
                minDiff = std::abs(requestedTimeMs - startEdge);
                bestSnap = startEdge;
            }
            if (std::abs(requestedTimeMs - endEdge) < minDiff) {
                minDiff = std::abs(requestedTimeMs - endEdge);
                bestSnap = endEdge;
            }
        }
    }

    // Also snap to 0
    if (std::abs(requestedTimeMs - 0) < minDiff) {
        bestSnap = 0;
    }

    return bestSnap;
}

} // namespace aicut::timeline
