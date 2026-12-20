import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window
    width: 820
    height: 700
    minimumWidth: 620
    minimumHeight: 560
    visible: true
    title: qsTr("System Information")
    color: "#111820"

    ScrollView {
        anchors.fill: parent
        clip: true

        ColumnLayout {
            width: Math.max(window.width - 48, 560)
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
                        text: "◇"
                        color: "#a4e0d5"
                        font.pixelSize: 25
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    Label {
                        text: "Your system"
                        color: "#f0f4f7"
                        font.pixelSize: 25
                        font.weight: Font.DemiBold
                    }
                    Label {
                        text: "A clear overview of this computer"
                        color: "#9aabb9"
                        font.pixelSize: 13
                    }
                }

                Button {
                    text: "Refresh"
                    onClicked: systemInformation.refresh()
                }
            }

            Rectangle {
                Layout.fillWidth: true
                radius: 18
                color: "#1b3038"
                border.color: "#31535b"
                implicitHeight: 112

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 18
                    spacing: 5
                    Label {
                        text: "OPERATING SYSTEM"
                        color: "#9bd6cb"
                        font.pixelSize: 10
                        font.bold: true
                        font.letterSpacing: 1.4
                    }
                    Label {
                        Layout.fillWidth: true
                        text: systemInformation.operatingSystem
                        color: "#f1f6f7"
                        font.pixelSize: 21
                        font.weight: Font.DemiBold
                        wrapMode: Text.WordWrap
                    }
                    Label {
                        text: "Distribution version: " + systemInformation.distributionVersion
                        color: "#b3c5c8"
                        font.pixelSize: 12
                    }
                }
            }

            Label {
                text: "SYSTEM DETAILS"
                color: "#8a9baa"
                font.pixelSize: 10
                font.bold: true
                font.letterSpacing: 1.4
            }

            GridLayout {
                Layout.fillWidth: true
                columns: window.width < 760 ? 1 : 2
                columnSpacing: 12
                rowSpacing: 12

                Repeater {
                    model: [
                        { label: "Kernel", value: systemInformation.kernelVersion, hint: "The core that connects software to hardware" },
                        { label: "Desktop environment", value: systemInformation.desktopEnvironment, hint: "The desktop session in use" },
                        { label: "Session type", value: systemInformation.sessionType, hint: "How the desktop draws its display" },
                        { label: "Processor", value: systemInformation.processor, hint: "The main processing chip" },
                        { label: "Architecture", value: systemInformation.architecture, hint: "The processor instruction platform" },
                        { label: "Graphics", value: systemInformation.graphics, hint: "Graphics hardware detected from system information" },
                        { label: "Installed memory", value: systemInformation.totalMemory, hint: "Total physical memory reported by Linux" },
                        { label: "Available memory", value: systemInformation.availableMemory, hint: "Memory currently available to applications" }
                    ]

                    delegate: Rectangle {
                        required property var modelData
                        Layout.fillWidth: true
                        implicitHeight: 104
                        radius: 14
                        color: "#1a242e"
                        border.color: "#2c3b48"

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 14
                            spacing: 5
                            Label {
                                text: modelData.label
                                color: "#9bd6cb"
                                font.pixelSize: 11
                                font.weight: Font.DemiBold
                            }
                            Label {
                                Layout.fillWidth: true
                                text: modelData.value
                                color: "#edf2f5"
                                font.pixelSize: 14
                                font.weight: Font.DemiBold
                                wrapMode: Text.WordWrap
                                maximumLineCount: 2
                                elide: Text.ElideRight
                            }
                            Label {
                                Layout.fillWidth: true
                                text: modelData.hint
                                color: "#8798a7"
                                font.pixelSize: 10
                                wrapMode: Text.WordWrap
                            }
                        }
                    }
                }
            }

            Label {
                Layout.fillWidth: true
                text: "Information is read locally. Some details may be unavailable on certain computers. Micorid does not upload this information."
                color: "#8293a2"
                font.pixelSize: 11
                wrapMode: Text.WordWrap
            }
        }
    }
}
