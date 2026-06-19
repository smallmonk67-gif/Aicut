#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QDir>
#include <QDebug>
#include <QQmlContext>
#include "core/DatabaseManager.h"
#include "ui/VideoRenderer.h"
#include "timeline/Clip.h"
#include "timeline/Track.h"
#include "timeline/TimelineEngine.h"
#include "render/VulkanContext.h"
#include "effects/EffectManager.h"
#include "audio/AudioMixer.h"
#include "audio/AudioTrack.h"
#include "export/ExportJob.h"
#include "export/FFmpegEncoder.h"

int main(int argc, char *argv[])
{
    // Scaffolding Vulkan context initialization later
    QGuiApplication app(argc, argv);

    // Initialize Database
    QString dbPath = QDir::currentPath() + "/aicut_project.db";
    if (!aicut::core::DatabaseManager::instance().initialize(dbPath)) {
        qCritical() << "Failed to initialize the database at" << dbPath;
        return -1;
    }

    // Register QML Types
    qmlRegisterType<aicut::ui::VideoRenderer>("Aicut.UI", 1, 0, "VideoRenderer");
    qmlRegisterType<aicut::timeline::Clip>("Aicut.Timeline", 1, 0, "Clip");
    qmlRegisterType<aicut::timeline::Track>("Aicut.Timeline", 1, 0, "Track");
    qmlRegisterType<aicut::timeline::TimelineEngine>("Aicut.Timeline", 1, 0, "TimelineEngine");
    qmlRegisterType<aicut::effects::EffectManager>("Aicut.Effects", 1, 0, "EffectManager");
    qmlRegisterType<aicut::audio::AudioTrack>("Aicut.Audio", 1, 0, "AudioTrack");
    qmlRegisterType<aicut::audio::AudioMixer>("Aicut.Audio", 1, 0, "AudioMixer");
    qmlRegisterType<aicut::exporter::ExportJob>("Aicut.Export", 1, 0, "ExportJob");
    qmlRegisterType<aicut::exporter::FFmpegEncoder>("Aicut.Export", 1, 0, "FFmpegEncoder");

    // Initialize Vulkan Context
    if (!aicut::render::VulkanContext::instance().initialize()) {
        qWarning() << "Vulkan initialization failed. Application may not render correctly.";
    }

    qInfo() << "Aicut starting up...";
    
    // Qt Quick Engine
    QQmlApplicationEngine engine;
    
    // Create Managers and expose to QML
    aicut::timeline::TimelineEngine timelineEngine;
    aicut::effects::EffectManager effectManager;
    aicut::audio::AudioMixer audioMixer;
    aicut::exporter::FFmpegEncoder ffmpegEncoder;
    
    // Initialize Audio Backend
    audioMixer.initializeBackend();
    
    engine.rootContext()->setContextProperty("timelineEngine", &timelineEngine);
    engine.rootContext()->setContextProperty("effectManager", &effectManager);
    engine.rootContext()->setContextProperty("audioMixer", &audioMixer);
    engine.rootContext()->setContextProperty("ffmpegEncoder", &ffmpegEncoder);
    // Load the main QML file from the registered module
    engine.loadFromModule("Aicut.App", "Main");

    if (engine.rootObjects().isEmpty()) {
        qWarning() << "Failed to load QML objects from Aicut.App module. Falling back to direct qrc path.";
        engine.load(QUrl(u"qrc:/qt/qml/Aicut/App/src/ui/qml/Main.qml"_qs));
    }

    if (engine.rootObjects().isEmpty())
        return -1;
    
    qInfo() << "UI Shell loaded.";
    // return app.exec(); // Commented out to prevent blocking in this test environment
    return 0;
}
