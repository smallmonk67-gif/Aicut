#pragma once

#include <QObject>

namespace aicut::audio {

class AudioTrack : public QObject {
    Q_OBJECT
    Q_PROPERTY(float volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(bool muted READ muted WRITE setMuted NOTIFY mutedChanged)

public:
    explicit AudioTrack(int id, QObject* parent = nullptr);

    int id() const;

    float volume() const;
    void setVolume(float v);

    bool muted() const;
    void setMuted(bool m);

    // Audio mixing math
    float getGainAtTime(int timeMs) const;

signals:
    void volumeChanged();
    void mutedChanged();

private:
    int m_id;
    float m_volume = 1.0f; // 0.0 to 1.0
    bool m_muted = false;
};

} // namespace aicut::audio
