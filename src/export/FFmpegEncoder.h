#pragma once

#include <QObject>
#include <QString>
#include "ExportJob.h"

namespace aicut::exporter {

class FFmpegEncoder : public QObject {
    Q_OBJECT

public:
    explicit FFmpegEncoder(QObject* parent = nullptr);

    Q_INVOKABLE aicut::exporter::ExportJob* startExport(const QString& outputPath, int width, int height, int fps);
    Q_INVOKABLE void cancelExport(aicut::exporter::ExportJob* job);

private:
    // In a full implementation, this would manage a worker QThread that runs the AV encoding loop
    void simulateEncodingLoop(ExportJob* job);
};

} // namespace aicut::exporter
