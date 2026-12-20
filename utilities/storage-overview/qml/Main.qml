import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window
    width: 820
    height: 720
    minimumWidth: 560
    minimumHeight: 480
    visible: true
    title: qsTr("Storage Overview")
    color: "#111820"

    ScrollView {
        anchors.fill: parent
        clip: true

        ColumnLayout {
            width: Math.max(window.width - 48, 520)
            anchors.margins: 24
            spacing: 18

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Rectangle {
                    width: 44
                    height: 44
                    radius: 14
                    color: "#24444a"
                    Text {
                        anchors.centerIn: parent
                        text: "▤"
                        color: "#a4e0d5"
                        font.pixelSize: 24
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    Label {
                        text: "Your storage"
                        color: "#f0f4f7"
                        font.pixelSize: 25
                        font.weight: Font.DemiBold
                    }
                    Label {
                        text: "A clear view of mounted storage volumes"
                        color: "#9aabb9"
                        font.pixelSize: 13
                    }
                }

                Button {
                    text: "Refresh"
                    onClicked: storageOverview.refresh()
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Label {
                    Layout.fillWidth: true
                    text: storageOverview.volumes.length + " mounted volume(s)"
                    color: "#9bd6cb"
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                }
                Label {
                    text: storageOverview.lastUpdated.length
                        ? "Updated " + storageOverview.lastUpdated : ""
                    color: "#8293a2"
                    font.pixelSize: 10
                }
            }

            Rectangle {
                Layout.fillWidth: true
                visible: storageOverview.volumes.length === 0
                radius: 16
                color: "#1a242e"
                border.color: "#2c3b48"
                implicitHeight: 130

                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: 6
                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: "No storage details available"
                        color: "#edf2f5"
                        font.pixelSize: 16
                        font.weight: Font.DemiBold
                    }
                    Label {
                        Layout.maximumWidth: window.width - 100
                        text: "No mounted filesystem with readable capacity information was found."
                        color: "#9aabb9"
                        wrapMode: Text.WordWrap
                        horizontalAlignment: Text.AlignHCenter
                    }
                }
            }

            Repeater {
                model: storageOverview.volumes

                delegate: Rectangle {
                    required property var modelData
                    Layout.fillWidth: true
                    implicitHeight: details.implicitHeight + 32
                    radius: 16
                    color: "#1a242e"
                    border.color: "#2c3b48"

                    ColumnLayout {
                        id: details
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 10

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2
                                Label {
                                    Layout.fillWidth: true
                                    text: modelData.label
                                    color: "#edf2f5"
                                    font.pixelSize: 16
                                    font.weight: Font.DemiBold
                                    elide: Text.ElideRight
                                }
                                Label {
                                    Layout.fillWidth: true
                                    text: modelData.mountPoint
                                    color: "#9aabb9"
                                    font.pixelSize: 11
                                    elide: Text.ElideMiddle
                                }
                            }
                            Rectangle {
                                visible: modelData.readOnly
                                radius: 8
                                color: "#3b3428"
                                implicitWidth: readOnlyLabel.implicitWidth + 16
                                implicitHeight: 25
                                Label {
                                    id: readOnlyLabel
                                    anchors.centerIn: parent
                                    text: "Read-only"
                                    color: "#e5c58c"
                                    font.pixelSize: 10
                                }
                            }
                        }

                        ProgressBar {
                            Layout.fillWidth: true
                            from: 0
                            to: 100
                            value: modelData.usedPercent
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            Label {
                                Layout.fillWidth: true
                                text: modelData.usedText + " used"
                                color: "#dce5e9"
                                font.pixelSize: 11
                            }
                            Label {
                                text: modelData.usedPercent + "%"
                                color: "#9bd6cb"
                                font.pixelSize: 11
                                font.weight: Font.DemiBold
                            }
                        }

                        GridLayout {
                            Layout.fillWidth: true
                            columns: window.width < 650 ? 1 : 2
                            columnSpacing: 16
                            rowSpacing: 6

                            Label {
                                text: "Total: " + modelData.totalText
                                color: "#9aabb9"
                                font.pixelSize: 11
                            }
                            Label {
                                text: "Free: " + modelData.freeText
                                color: "#9aabb9"
                                font.pixelSize: 11
                            }
                            Label {
                                text: "Available to you: " + modelData.availableText
                                color: "#9aabb9"
                                font.pixelSize: 11
                            }
                            Label {
                                text: "Filesystem: " + modelData.filesystem
                                color: "#9aabb9"
                                font.pixelSize: 11
                            }
                        }
                    }
                }
            }

            Label {
                Layout.fillWidth: true
                text: "This page lists mounted filesystems, not necessarily physical drives. Capacity comes from filesystem information. Micorid does not scan files, change partitions, or mount and unmount volumes."
                color: "#8293a2"
                font.pixelSize: 11
                wrapMode: Text.WordWrap
            }
        }
    }
}
