#pragma once

#include <QObject>
#include <QList>
#include "Clip.h"

namespace aicut::timeline {

class Track : public QObject {
    Q_OBJECT
    Q_PROPERTY(int id READ id CONSTANT)
    Q_PROPERTY(bool isMainTrack READ isMainTrack CONSTANT)

public:
    explicit Track(int id, bool isMainTrack, QObject* parent = nullptr);

    int id() const;
    bool isMainTrack() const;

    Q_INVOKABLE aicut::timeline::Clip* addClip(int durationMs);
    Q_INVOKABLE void removeClip(aicut::timeline::Clip* clip);
    
    const QList<Clip*>& clips() const;
    void sortClips();

    // Magnet Logic helper
    void applyMagnetLogic();

signals:
    void clipAdded(aicut::timeline::Clip* clip);
    void clipRemoved(aicut::timeline::Clip* clip);
    void trackUpdated();

private:
    int m_id;
    bool m_isMainTrack;
    QList<Clip*> m_clips;
    int m_nextClipId = 1;
};

} // namespace aicut::timeline
