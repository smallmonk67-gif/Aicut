import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    id: root
    width: 1280
    height: 720
    visible: true
    title: "Aicut NLE"
    color: "#181818" // CapCut-style dark background

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TopNavBar {
            Layout.fillWidth: true
            Layout.preferredHeight: 50
        }

        // Middle section: Media Pool (left), Preview (center), Properties (right)
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 1

            // Media Pool Placeholder
            Rectangle {
                Layout.preferredWidth: 300
                Layout.fillHeight: true
                color: "#222222"
                Text {
                    anchors.centerIn: parent
                    text: "Media Pool"
                    color: "#888888"
                }
            }

            PreviewMonitor {
                Layout.fillWidth: true
                Layout.fillHeight: true
            }

            // Properties Panel Placeholder
            Rectangle {
                Layout.preferredWidth: 300
                Layout.fillHeight: true
                color: "#222222"
                Text {
                    anchors.centerIn: parent
                    text: "Properties"
                    color: "#888888"
                }
            }
        }

        TimelinePanel {
            Layout.fillWidth: true
            Layout.preferredHeight: root.height * 0.4
        }
    }
}
