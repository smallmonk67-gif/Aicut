import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    color: "#222222"

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Toolbar
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 30
            color: "#1a1a1a"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 10
                spacing: 15

                Text {
                    text: "Timeline"
                    color: "white"
                    font.pixelSize: 14
                }

                Item { Layout.fillWidth: true }
                
                Text {
                    text: "00:00:00:00"
                    color: "#0078D7"
                    font.family: "Monospace"
                    font.pixelSize: 14
                }
            }
        }

        // Tracks Area
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            Rectangle {
                width: parent.width
                height: 500
                color: "#181818"

                // Time ruler
                Rectangle {
                    width: parent.width
                    height: 25
                    color: "#282828"
                    // Placeholder ticks
                    Row {
                        spacing: 90
                        Repeater {
                            model: 20
                            Rectangle { width: 1; height: 10; color: "#555"; anchors.bottom: parent.bottom }
                        }
                    }
                }

                // Track list (Scaffold)
                Column {
                    y: 30
                    width: parent.width
                    spacing: 5

                    // Video Track 1
                    Rectangle {
                        width: parent.width
                        height: 80
                        color: "#262626"

                        Rectangle {
                            x: 50
                            y: 10
                            width: 300
                            height: 60
                            color: "#0078D7"
                            radius: 4
                            opacity: 0.8
                            Text {
                                anchors.centerIn: parent
                                text: "Video Clip 1"
                                color: "white"
                            }
                        }
                    }

                    // Audio Track 1
                    Rectangle {
                        width: parent.width
                        height: 60
                        color: "#262626"
                        
                        Rectangle {
                            x: 50
                            y: 10
                            width: 300
                            height: 40
                            color: "#008a00"
                            radius: 4
                            opacity: 0.8
                            Text {
                                anchors.centerIn: parent
                                text: "Audio Clip 1"
                                color: "white"
                            }
                        }
                    }
                }

                // Playhead
                Rectangle {
                    x: 100
                    y: 0
                    width: 2
                    height: parent.height
                    color: "#ffffff"
                    
                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: 0
                        width: 10
                        height: 10
                        color: "#ffffff"
                        radius: 5
                    }
                }
            }
        }
    }
}
