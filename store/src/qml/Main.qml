import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window

    width: 1280
    height: 820
    minimumWidth: 960
    minimumHeight: 640
    visible: true
    title: qsTr("Micorid Store")
    color: "#10151d"

    property string selectedCategory: "Discover"
    property string searchText: ""
    property var selectedApp: null

    property var categories: [
        { name: "Discover", icon: "✦" },
        { name: "Internet", icon: "◎" },
        { name: "Productivity", icon: "▤" },
        { name: "Multimedia", icon: "♫" },
        { name: "Graphics", icon: "◈" },
        { name: "Utilities", icon: "⌘" }
    ]

    // Sample entries are used until the live Debian software catalogue is connected.
    property var catalog: [
        { name: "Firefox", subtitle: "Browse the web", category: "Internet", initials: "F", color: "#e87945", description: "A web browser for exploring websites, watching videos, and using web apps." },
        { name: "Thunderbird", subtitle: "Email and calendars", category: "Internet", initials: "T", color: "#668ee8", description: "An email application for managing your inbox and messages." },
        { name: "LibreOffice", subtitle: "Documents and spreadsheets", category: "Productivity", initials: "L", color: "#3988b8", description: "A productivity suite for writing documents, working with spreadsheets, and creating presentations." },
        { name: "KWrite", subtitle: "Simple text editing", category: "Productivity", initials: "K", color: "#6b9b84", description: "A lightweight text editor for notes and plain-text files." },
        { name: "VLC", subtitle: "Play audio and video", category: "Multimedia", initials: "V", color: "#e6a33d", description: "A media player that supports many common audio and video formats." },
        { name: "Kdenlive", subtitle: "Video editing", category: "Multimedia", initials: "K", color: "#8069bd", description: "A video editor for arranging clips, adding transitions, and creating projects." },
        { name: "GIMP", subtitle: "Image editing", category: "Graphics", initials: "G", color: "#8c9b4c", description: "An image editor for photo adjustments, image composition, and artwork." },
        { name: "Krita", subtitle: "Digital painting", category: "Graphics", initials: "K", color: "#4f8e83", description: "A digital painting application for illustrations and creative artwork." },
        { name: "Dolphin", subtitle: "Manage your files", category: "Utilities", initials: "D", color: "#4e91c4", description: "The KDE file manager for browsing folders and organising files." }
    ]

    function visibleApps() {
        const query = searchText.trim().toLowerCase()
        return catalog.filter(function(app) {
            const categoryMatches = selectedCategory === "Discover" || app.category === selectedCategory
            const searchMatches = query.length === 0
                || app.name.toLowerCase().includes(query)
                || app.subtitle.toLowerCase().includes(query)
                || app.category.toLowerCase().includes(query)
            return categoryMatches && searchMatches
        })
    }

    component StoreButton: Button {
        property bool selected: false
        Layout.fillWidth: true
        implicitHeight: 44
        leftPadding: 14
        rightPadding: 14
        background: Rectangle {
            radius: 12
            color: parent.selected ? "#263d4a" : (parent.hovered ? "#202a36" : "transparent")
            border.width: parent.selected ? 1 : 0
            border.color: "#416b78"
        }
        contentItem: RowLayout {
            spacing: 12
            Label {
                text: parent.parent.iconText
                color: parent.parent.selected ? "#8bd6ca" : "#9aa8b7"
                font.pixelSize: 17
            }
            Label {
                Layout.fillWidth: true
                text: parent.parent.text
                color: parent.parent.selected ? "#eff8f7" : "#c3ccd6"
                font.pixelSize: 14
                font.weight: parent.parent.selected ? Font.DemiBold : Font.Normal
            }
        }
        property string iconText: "•"
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 18

        Rectangle {
            Layout.preferredWidth: 218
            Layout.fillHeight: true
            radius: 22
            color: "#171f2a"
            border.color: "#263341"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 18

                RowLayout {
                    spacing: 10
                    Rectangle {
                        width: 38
                        height: 38
                        radius: 12
                        color: "#244b50"
                        Rectangle {
                            width: 16
                            height: 16
                            x: 8
                            y: 8
                            radius: 4
                            rotation: 45
                            color: "#a4e0d5"
                        }
                        Rectangle {
                            width: 9
                            height: 9
                            x: 20
                            y: 20
                            radius: 3
                            rotation: 45
                            color: "#d49b72"
                        }
                    }
                    ColumnLayout {
                        spacing: 1
                        Label {
                            text: "Micorid"
                            color: "#f0f4f7"
                            font.pixelSize: 17
                            font.weight: Font.DemiBold
                        }
                        Label {
                            text: "STORE"
                            color: "#8293a4"
                            font.pixelSize: 10
                            font.letterSpacing: 2.2
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: "#293644"
                }

                Label {
                    text: "BROWSE"
                    color: "#758698"
                    font.pixelSize: 10
                    font.bold: true
                    font.letterSpacing: 1.5
                }

                Repeater {
                    model: window.categories
                    delegate: StoreButton {
                        required property var modelData
                        text: modelData.name
                        iconText: modelData.icon
                        selected: window.selectedCategory === modelData.name
                        onClicked: window.selectedCategory = modelData.name
                    }
                }

                Item { Layout.fillHeight: true }

                Rectangle {
                    Layout.fillWidth: true
                    radius: 14
                    color: "#202c37"
                    border.color: "#30414d"
                    implicitHeight: 94
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 5
                        Label {
                            text: "A little note"
                            color: "#e0e9ed"
                            font.pixelSize: 12
                            font.weight: Font.DemiBold
                        }
                        Label {
                            Layout.fillWidth: true
                            text: "The Store is taking shape. Live software listings and installation are coming next."
                            color: "#9aaab7"
                            wrapMode: Text.WordWrap
                            font.pixelSize: 11
                        }
                    }
                }

                Label {
                    text: "MICORID STORE 0.1"
                    color: "#647486"
                    font.pixelSize: 9
                    font.letterSpacing: 1
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 18

            RowLayout {
                Layout.fillWidth: true
                spacing: 16

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 3
                    Label {
                        text: "Discover applications"
                        color: "#f1f5f8"
                        font.pixelSize: 25
                        font.weight: Font.DemiBold
                    }
                    Label {
                        text: "A home for the software you use every day."
                        color: "#98a8b8"
                        font.pixelSize: 13
                    }
                }

                TextField {
                    id: searchField
                    Layout.preferredWidth: 290
                    Layout.preferredHeight: 44
                    placeholderText: "Search applications"
                    leftPadding: 42
                    color: "#edf3f7"
                    placeholderTextColor: "#7e8d9b"
                    background: Rectangle {
                        radius: 13
                        color: "#1a2430"
                        border.color: searchField.activeFocus ? "#5c9e9b" : "#2a3948"
                    }
                    onTextChanged: window.searchText = text
                    Label {
                        anchors.left: parent.left
                        anchors.leftMargin: 15
                        anchors.verticalCenter: parent.verticalCenter
                        text: "⌕"
                        color: "#91a4b3"
                        font.pixelSize: 22
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 176
                radius: 22
                clip: true
                color: "#1d3941"
                border.color: "#31545a"

                Rectangle {
                    width: 280
                    height: 280
                    radius: 140
                    x: parent.width - 220
                    y: -110
                    color: "#2c6565"
                    opacity: 0.45
                }
                Rectangle {
                    width: 170
                    height: 170
                    radius: 85
                    x: parent.width - 125
                    y: 52
                    color: "#b47b54"
                    opacity: 0.22
                }

                ColumnLayout {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: 28
                    width: parent.width * 0.65
                    spacing: 9
                    Label {
                        text: "THE MICORID SOFTWARE EXPERIENCE"
                        color: "#9bd6cb"
                        font.pixelSize: 10
                        font.bold: true
                        font.letterSpacing: 1.7
                    }
                    Label {
                        text: "Find your next favourite app."
                        color: "#f4f7f7"
                        font.pixelSize: 24
                        font.weight: Font.DemiBold
                        wrapMode: Text.WordWrap
                    }
                    Label {
                        Layout.fillWidth: true
                        text: "Explore a carefully organised collection of tools for work, creativity, and everyday life."
                        color: "#c0d2d2"
                        font.pixelSize: 13
                        wrapMode: Text.WordWrap
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Label {
                    Layout.fillWidth: true
                    text: window.selectedCategory === "Discover" ? "Popular picks" : window.selectedCategory
                    color: "#edf2f6"
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                }
                Label {
                    text: window.visibleApps().length + " apps"
                    color: "#8394a5"
                    font.pixelSize: 12
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 18
                color: "#141c26"
                border.color: "#253342"

                ScrollView {
                    anchors.fill: parent
                    anchors.margins: 16
                    clip: true

                    GridLayout {
                        width: parent.width
                        columns: window.width < 1120 ? 2 : 3
                        columnSpacing: 13
                        rowSpacing: 13

                        Repeater {
                            model: window.visibleApps()
                            delegate: Rectangle {
                                required property var modelData
                                Layout.fillWidth: true
                                Layout.preferredHeight: 166
                                radius: 16
                                color: "#1b2632"
                                border.color: "#2b3a49"

                                ColumnLayout {
                                    anchors.fill: parent
                                    anchors.margins: 14
                                    spacing: 8

                                    RowLayout {
                                        Layout.fillWidth: true
                                        spacing: 11
                                        Rectangle {
                                            width: 43
                                            height: 43
                                            radius: 13
                                            color: modelData.color
                                            Label {
                                                anchors.centerIn: parent
                                                text: modelData.initials
                                                color: "#ffffff"
                                                font.pixelSize: 20
                                                font.bold: true
                                            }
                                        }
                                        ColumnLayout {
                                            Layout.fillWidth: true
                                            spacing: 2
                                            Label {
                                                Layout.fillWidth: true
                                                text: modelData.name
                                                color: "#eef3f6"
                                                font.pixelSize: 14
                                                font.weight: Font.DemiBold
                                                elide: Text.ElideRight
                                            }
                                            Label {
                                                Layout.fillWidth: true
                                                text: modelData.category
                                                color: "#8294a5"
                                                font.pixelSize: 11
                                            }
                                        }
                                    }

                                    Label {
                                        Layout.fillWidth: true
                                        Layout.fillHeight: true
                                        text: modelData.subtitle
                                        color: "#aab8c5"
                                        font.pixelSize: 12
                                        wrapMode: Text.WordWrap
                                    }

                                    RowLayout {
                                        Layout.fillWidth: true
                                        Label {
                                            Layout.fillWidth: true
                                            text: "Catalogue preview"
                                            color: "#718494"
                                            font.pixelSize: 10
                                        }
                                        Button {
                                            text: "Details"
                                            onClicked: {
                                                window.selectedApp = modelData
                                                detailsDialog.open()
                                            }
                                            background: Rectangle {
                                                radius: 9
                                                color: parent.hovered ? "#31515b" : "#263d49"
                                            }
                                            contentItem: Label {
                                                text: parent.text
                                                color: "#c4e8e1"
                                                font.pixelSize: 11
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        Label {
                            Layout.columnSpan: window.width < 1120 ? 2 : 3
                            Layout.fillWidth: true
                            visible: window.visibleApps().length === 0
                            text: "No applications match that search. Try another name or category."
                            color: "#9aabba"
                            horizontalAlignment: Text.AlignHCenter
                            padding: 28
                        }
                    }
                }
            }

            Label {
                Layout.fillWidth: true
                text: "Preview catalogue only · App installation is not connected in this version"
                color: "#728394"
                font.pixelSize: 10
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }

    Dialog {
        id: detailsDialog
        modal: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(460, window.width - 40)
        title: window.selectedApp ? window.selectedApp.name : "Application details"
        standardButtons: Dialog.Close

        background: Rectangle {
            radius: 18
            color: "#1a2530"
            border.color: "#3a4b59"
        }

        contentItem: ColumnLayout {
            spacing: 12
            Label {
                Layout.fillWidth: true
                text: window.selectedApp ? window.selectedApp.description : ""
                color: "#c3ced8"
                wrapMode: Text.WordWrap
                font.pixelSize: 13
            }
            Rectangle {
                Layout.fillWidth: true
                radius: 10
                color: "#26333f"
                implicitHeight: 58
                Label {
                    anchors.fill: parent
                    anchors.margins: 12
                    text: "This is a sample catalogue entry. Micorid Store will connect to Debian's software catalogue and package installer in a later milestone."
                    color: "#9eafbd"
                    wrapMode: Text.WordWrap
                    font.pixelSize: 11
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }
}
