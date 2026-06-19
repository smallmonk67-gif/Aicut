import QtQuick
import Aicut.UI

Rectangle {
    color: "#181818"

    Rectangle {
        anchors.centerIn: parent
        width: parent.width * 0.9
        height: parent.height * 0.9
        color: "black"

        VideoRenderer {
            id: videoRenderer
            anchors.fill: parent
        }

        Text {
            anchors.centerIn: parent
            text: "Preview Monitor"
            color: "#555555"
            visible: true // Set to false when video is actually playing
        }
    }
}
