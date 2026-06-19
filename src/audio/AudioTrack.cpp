#include "AudioTrack.h"

namespace aicut::audio {

AudioTrack::AudioTrack(int id, QObject* parent) : QObject(parent), m_id(id) {}

int AudioTrack::id() const { return m_id; }

float AudioTrack::volume() const { return m_volume; }
void AudioTrack::setVolume(float v) {
    if (m_volume != v) {
        m_volume = v;
        emit volumeChanged();
    }
}

bool AudioTrack::muted() const { return m_muted; }
void AudioTrack::setMuted(bool m) {
    if (m_muted != m) {
        m_muted = m;
        emit mutedChanged();
    }
}

float AudioTrack::getGainAtTime(int timeMs) const {
    // Scaffold: In the future, this will interpolate between keyframes.
    // For now, it just returns the static track volume.
    if (m_muted) return 0.0f;
    return m_volume;
}

} // namespace aicut::audio
