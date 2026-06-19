#include "FFmpegEncoder.h"
#include <QDebug>
#include <QTimer>

namespace aicut::exporter {

FFmpegEncoder::FFmpegEncoder(QObject* parent) : QObject(parent) {}

ExportJob* FFmpegEncoder::startExport(const QString& outputPath, int width, int height, int fps) {
    qInfo() << "Starting export to" << outputPath << width << "x" << height << "@" << fps << "fps";
    
    ExportJob* job = new ExportJob(this);
    job->setStatus("Initializing Hardware Encoder (libavcodec)...");
    job->setIsRunning(true);
    job->setProgress(0.0f);

    // Scaffold: Simulate an encoding loop using QTimer instead of blocking the main thread
    simulateEncodingLoop(job);

    return job;
}

void FFmpegEncoder::cancelExport(ExportJob* job) {
    if (job && job->isRunning()) {
        qWarning() << "Export cancelled by user.";
        job->setIsRunning(false);
        job->setStatus("Cancelled");
    }
}

void FFmpegEncoder::simulateEncodingLoop(ExportJob* job) {
    // In reality, this lives in a QThread pulling frames from Vulkan and mixing audio
    static int currentFrame = 0;
    const int totalFrames = 300; // Fake 10-second video at 30fps
    currentFrame = 0;

    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (!job->isRunning()) {
            timer->stop();
            timer->deleteLater();
            return;
        }

        currentFrame += 5; // encode 5 frames per tick
        float prog = static_cast<float>(currentFrame) / totalFrames;
        job->setProgress(prog);
        job->setStatus(QString("Encoding frame %1 of %2...").arg(currentFrame).arg(totalFrames));

        if (currentFrame >= totalFrames) {
            job->setProgress(1.0f);
            job->setStatus("Export Complete");
            job->setIsRunning(false);
            qInfo() << "Export finished successfully!";
            timer->stop();
            timer->deleteLater();
        }
    });

    timer->start(100); // Tick every 100ms
}

} // namespace aicut::exporter
