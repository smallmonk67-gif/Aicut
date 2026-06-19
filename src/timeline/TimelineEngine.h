#pragma once

#include <QObject>
#include <QList>
#include "Track.h"

namespace aicut::timeline {

class TimelineEngine : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool magnetEnabled READ magnetEnabled WRITE setMagnetEnabled NOTIFY magnetEnabledChanged)
    Q_PROPERTY(bool snappingEnabled READ snappingEnabled WRITE setSnappingEnabled NOTIFY snappingEnabledChanged)

public:
    explicit TimelineEngine(QObject* parent = nullptr);

    bool magnetEnabled() const;
    void setMagnetEnabled(bool enabled);

    bool snappingEnabled() const;
    void setSnappingEnabled(bool enabled);

    Q_INVOKABLE aicut::timeline::Track* mainTrack() const;
    
    Q_INVOKABLE int calculateSnapPosition(int requestedTimeMs) const;

signals:
    void magnetEnabledChanged();
    void snappingEnabledChanged();

private:
    bool m_magnetEnabled = true;
    bool m_snappingEnabled = true;
    const int SNAPPING_TOLERANCE_MS = 10;
    
    QList<Track*> m_tracks;
};

} // namespace aicut::timeline
