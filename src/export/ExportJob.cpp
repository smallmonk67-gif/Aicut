#include "ExportJob.h"

namespace aicut::exporter {

ExportJob::ExportJob(QObject* parent) : QObject(parent) {}

float ExportJob::progress() const { return m_progress; }
void ExportJob::setProgress(float p) {
    if (m_progress != p) {
        m_progress = p;
        emit progressChanged();
    }
}

QString ExportJob::status() const { return m_status; }
void ExportJob::setStatus(const QString& s) {
    if (m_status != s) {
        m_status = s;
        emit statusChanged();
    }
}

bool ExportJob::isRunning() const { return m_isRunning; }
void ExportJob::setIsRunning(bool r) {
    if (m_isRunning != r) {
        m_isRunning = r;
        emit isRunningChanged();
    }
}

} // namespace aicut::exporter
