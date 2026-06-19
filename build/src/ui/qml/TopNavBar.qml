import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    color: "#111111"

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 20

        Text {
            text: "Aicut"
            color: "white"
            font.bold: true
            font.pixelSize: 18
        }

        Item { Layout.fillWidth: true } // Spacer

        Button {
            text: "Export"
            background: Rectangle {
                color: parent.pressed ? "#0055aa" : "#0078D7"
                radius: 4
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
