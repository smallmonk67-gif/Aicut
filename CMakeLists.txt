cmake_minimum_required(VERSION 3.25)
project(Aicut VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 Components
find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml Sql Concurrent Network Multimedia)

# Find FFmpeg components using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET libavcodec libavformat libavutil libavfilter libswscale)

# Find SQLite3
find_package(SQLite3 REQUIRED)

# Include directories
include_directories(
    src
)

# Source files
set(SOURCES
    src/main.cpp
    src/core/DatabaseManager.cpp
    src/render/FrameBufferManager.cpp
    src/render/FFmpegDecoder.cpp
    src/ui/VideoRenderer.cpp
    src/timeline/Clip.cpp
    src/timeline/Track.cpp
    src/timeline/TimelineEngine.cpp
    src/render/VulkanContext.cpp
    src/effects/EffectManager.cpp
    src/audio/AudioTrack.cpp
    src/audio/AudioMixer.cpp
    src/export/ExportJob.cpp
    src/export/FFmpegEncoder.cpp
)

# Define the executable
qt_add_qml_module(aicut
    URI Aicut.App
    VERSION 1.0
    QML_FILES
        src/ui/qml/Main.qml
        src/ui/qml/TopNavBar.qml
        src/ui/qml/PreviewMonitor.qml
        src/ui/qml/TimelinePanel.qml
)

# Link libraries
target_link_libraries(aicut PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::Qml
    Qt6::Sql
    Qt6::Concurrent
    Qt6::Network
    Qt6::Multimedia
    PkgConfig::FFMPEG
    SQLite3::SQLite3
)

# Enable Qt extensions
set_target_properties(aicut PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

# Finalize the executable (Qt6 specific)
qt_finalize_executable(aicut)
