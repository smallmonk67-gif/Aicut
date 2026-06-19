#pragma once

#include <QObject>
#include <QString>

namespace aicut::exporter {

class ExportJob : public QObject {
    Q_OBJECT
    Q_PROPERTY(float progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(bool isRunning READ isRunning NOTIFY isRunningChanged)

public:
    explicit ExportJob(QObject* parent = nullptr);

    float progress() const;
    QString status() const;
    bool isRunning() const;

    void setProgress(float p);
    void setStatus(const QString& s);
    void setIsRunning(bool r);

signals:
    void progressChanged();
    void statusChanged();
    void isRunningChanged();

private:
    float m_progress = 0.0f;
    QString m_status = "Idle";
    bool m_isRunning = false;
};

} // namespace aicut::exporter
