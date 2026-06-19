#pragma once

#include <QObject>
#include <QList>
#include "AudioTrack.h"

namespace aicut::audio {

class AudioMixer : public QObject {
    Q_OBJECT
    Q_PROPERTY(float masterVolume READ masterVolume WRITE setMasterVolume NOTIFY masterVolumeChanged)

public:
    explicit AudioMixer(QObject* parent = nullptr);

    bool initializeBackend();

    float masterVolume() const;
    void setMasterVolume(float v);

    Q_INVOKABLE aicut::audio::AudioTrack* createTrack();
    
    // Core summing logic
    void mixAudioSamples(float* outBuffer, int numSamples, int timeMs);

signals:
    void masterVolumeChanged();

private:
    float m_masterVolume = 1.0f;
    QList<AudioTrack*> m_tracks;
    int m_nextTrackId = 1;
};

} // namespace aicut::audio
