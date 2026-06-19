#pragma once

#include <QObject>
#include <QString>

namespace aicut::timeline {

class Clip : public QObject {
    Q_OBJECT
    Q_PROPERTY(int id READ id CONSTANT)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(int startTimeMs READ startTimeMs WRITE setStartTimeMs NOTIFY startTimeMsChanged)
    Q_PROPERTY(int durationMs READ durationMs WRITE setDurationMs NOTIFY durationMsChanged)

public:
    explicit Clip(int id, QObject* parent = nullptr);

    int id() const;
    QString name() const;
    void setName(const QString& name);

    int startTimeMs() const;
    void setStartTimeMs(int ms);

    int durationMs() const;
    void setDurationMs(int ms);

signals:
    void nameChanged();
    void startTimeMsChanged();
    void durationMsChanged();

private:
    int m_id;
    QString m_name;
    int m_startTimeMs = 0;
    int m_durationMs = 0;
};

} // namespace aicut::timeline
