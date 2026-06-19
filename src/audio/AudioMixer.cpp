#include "AudioMixer.h"
#include <QDebug>

namespace aicut::audio {

AudioMixer::AudioMixer(QObject* parent) : QObject(parent) {}

bool AudioMixer::initializeBackend() {
    qInfo() << "Initializing Linux Audio Backend (ALSA/PulseAudio proxy)...";
    // Scaffold: Would initialize QAudioSink or libasound here.
    return true;
}

float AudioMixer::masterVolume() const { return m_masterVolume; }
void AudioMixer::setMasterVolume(float v) {
    if (m_masterVolume != v) {
        m_masterVolume = v;
        emit masterVolumeChanged();
    }
}

AudioTrack* AudioMixer::createTrack() {
    AudioTrack* track = new AudioTrack(m_nextTrackId++, this);
    m_tracks.append(track);
    qDebug() << "Created new audio track ID:" << track->id();
    return track;
}

void AudioMixer::mixAudioSamples(float* outBuffer, int numSamples, int timeMs) {
    // Scaffold: The actual summing algorithm
    // 1. Zero the buffer
    for (int i = 0; i < numSamples; ++i) {
        outBuffer[i] = 0.0f;
    }

    // 2. Iterate all tracks and sum
    for (AudioTrack* track : m_tracks) {
        float gain = track->getGainAtTime(timeMs);
        if (gain <= 0.0f) continue;
        
        // Simulating adding track samples to the master buffer
        for (int i = 0; i < numSamples; ++i) {
            // outBuffer[i] += trackSample[i] * gain;
        }
    }

    // 3. Apply Master Volume
    for (int i = 0; i < numSamples; ++i) {
        outBuffer[i] *= m_masterVolume;
    }
}

} // namespace aicut::audio
