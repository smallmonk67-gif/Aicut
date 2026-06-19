#include "Clip.h"

namespace aicut::timeline {

Clip::Clip(int id, QObject* parent) : QObject(parent), m_id(id) {}

int Clip::id() const { return m_id; }

QString Clip::name() const { return m_name; }
void Clip::setName(const QString& name) {
    if (m_name != name) {
        m_name = name;
        emit nameChanged();
    }
}

int Clip::startTimeMs() const { return m_startTimeMs; }
void Clip::setStartTimeMs(int ms) {
    if (m_startTimeMs != ms) {
        m_startTimeMs = ms;
        emit startTimeMsChanged();
    }
}

int Clip::durationMs() const { return m_durationMs; }
void Clip::setDurationMs(int ms) {
    if (m_durationMs != ms) {
        m_durationMs = ms;
        emit durationMsChanged();
    }
}

} // namespace aicut::timeline
