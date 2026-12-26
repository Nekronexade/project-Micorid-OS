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
    property string sourceFilter: unifiedCatalogModel.sourceFilter
    property var activeCatalogModel: unifiedCatalogModel
    property bool showingUpdates: false
    property string searchText: ""
    property var selectedApp: null
    property var selectedUpdate: null

    Connections {
        target: flatpakTransactionController
        function onOperationFinished(success) {
            if (success) flatpakCatalogModel.refresh()
        }
    }

    Connections {
        target: updateTransactionController
        function onOperationFinished(success) {
            if (success) {
                updateDiscoveryController.refresh()
                catalogModel.refresh()
                flatpakCatalogModel.refresh()
            }
        }
    }

    Connections {
        target: softwareTransactionController
        function onOperationFinished(success) {
            if (success) {
                catalogModel.refresh()
                flatpakCatalogModel.refresh()
            }
        }
    }

    property var categories: [
        { name: "Discover", icon: "✦", mode: "all" },
        { name: "Installed", icon: "✓", mode: "installed" },
        { name: "Available", icon: "＋", mode: "available" },
        { name: "Updates", icon: "↻", mode: "updates" }
    ]

    function setCategory(category) {
        selectedCategory = category.name
        showingUpdates = category.mode === "updates"
        if (showingUpdates) {
            activeCatalogModel = updateDiscoveryController
            if (searchText.length > 0)
                updateDiscoveryController.search(searchText)
            else
                updateDiscoveryController.refresh()
        } else {
            activeCatalogModel = unifiedCatalogModel
            unifiedCatalogModel.setViewMode(category.mode)
            if (searchText.length > 0)
                unifiedCatalogModel.search(searchText)
        }
    }

    Component.onCompleted: {
        unifiedCatalogModel.refresh()
        updateDiscoveryController.refresh()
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
                        onClicked: window.setCategory(modelData)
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
                            text: "Browse and manage applications from Debian and Flatpak in one place. Each source keeps its own safe installation rules."
                            color: "#9aaab7"
                            wrapMode: Text.WordWrap
                            font.pixelSize: 11
                        }
                    }
                }

                Label {
                    text: "MICORID STORE 0.7"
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
                    placeholderText: window.showingUpdates ? "Search updates" : "Search applications"
                    leftPadding: 42
                    color: "#edf3f7"
                    placeholderTextColor: "#7e8d9b"
                    background: Rectangle {
                        radius: 13
                        color: "#1a2430"
                        border.color: searchField.activeFocus ? "#5c9e9b" : "#2a3948"
                    }
                    onTextChanged: {
                        window.searchText = text
                        searchTimer.restart()
                    }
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
                        text: window.showingUpdates ? "Your apps, up to date." : "Find your next favourite app."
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
                visible: !window.showingUpdates
                Layout.fillWidth: true
                spacing: 10

                Label {
                    text: "SOFTWARE SOURCE"
                    color: "#8293a4"
                    font.pixelSize: 10
                    font.bold: true
                    font.letterSpacing: 1.1
                }

                Button {
                    text: "All sources"
                    highlighted: window.sourceFilter === "all"
                    onClicked: unifiedCatalogModel.setSourceFilter("all")
                }

                Button {
                    text: "Debian APT"
                    highlighted: window.sourceFilter === "debian"
                    onClicked: unifiedCatalogModel.setSourceFilter("debian")
                }

                Button {
                    text: "Flatpak"
                    highlighted: window.sourceFilter === "flatpak"
                    onClicked: unifiedCatalogModel.setSourceFilter("flatpak")
                }

                Item { Layout.fillWidth: true }
            }

            RowLayout {
                Layout.fillWidth: true
                Label {
                    Layout.fillWidth: true
                    text: window.showingUpdates ? "Available updates" : (window.selectedCategory === "Discover" ? "Applications" : window.selectedCategory)
                    color: "#edf2f6"
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                }
                Button {
                    text: "Refresh"
                    enabled: !window.activeCatalogModel.loading
                    onClicked: window.activeCatalogModel.refresh()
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
                Label {
                    text: window.activeCatalogModel.count + (window.showingUpdates ? " updates" : " apps")
                    color: "#8394a5"
                    font.pixelSize: 12
                }
            }

            Label {
                Layout.fillWidth: true
                text: window.activeCatalogModel.statusMessage
                color: window.activeCatalogModel.errorMessage.length > 0 ? "#e5a18c" : "#8394a5"
                font.pixelSize: 11
                wrapMode: Text.WordWrap
                visible: window.activeCatalogModel.loading || window.activeCatalogModel.count === 0 || window.activeCatalogModel.errorMessage.length > 0
            }

            RowLayout {
                Layout.fillWidth: true
                visible: updateTransactionController.statusMessage.length > 0 || updateTransactionController.errorMessage.length > 0
                Label {
                    Layout.fillWidth: true
                    text: updateTransactionController.statusMessage + (updateTransactionController.errorMessage.length > 0 ? "\n" + updateTransactionController.errorMessage : "")
                    color: updateTransactionController.errorMessage.length > 0 ? "#e5a18c" : "#9bd6cb"
                    wrapMode: Text.WordWrap
                    font.pixelSize: 11
                }
                Button {
                    visible: updateTransactionController.canCancel
                    text: "Cancel"
                    onClicked: updateTransactionController.cancel()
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
                            model: window.activeCatalogModel
                            delegate: Rectangle {
                                required property string name
                                required property string summary
                                required property string packageId
                                required property string version
                                required property string architecture
                                required property bool installed
                                required property string initials
                                required property string source
                                property string origin: model.origin || ""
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
                                            color: installed ? "#4e8d79" : "#416d86"
                                            Label {
                                                anchors.centerIn: parent
                                                text: initials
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
                                                text: name
                                                color: "#eef3f6"
                                                font.pixelSize: 14
                                                font.weight: Font.DemiBold
                                                elide: Text.ElideRight
                                            }
                                            Label {
                                                Layout.fillWidth: true
                                                text: window.showingUpdates ? "Update available" : (installed ? "Installed" : "Available")
                                                color: "#8294a5"
                                                font.pixelSize: 11
                                            }
                                        }
                                    }

                                    Label {
                                        Layout.fillWidth: true
                                        Layout.fillHeight: true
                                        text: summary
                                        color: "#aab8c5"
                                        font.pixelSize: 12
                                        wrapMode: Text.WordWrap
                                    }

                                    RowLayout {
                                        Layout.fillWidth: true
                                        Label {
                                            Layout.fillWidth: true
                                            text: (source === "flatpak" ? "Flatpak" : "Debian APT") + (window.showingUpdates ? (source === "flatpak" && origin.length > 0 ? " · " + origin : " · Update") : (installed ? " · Installed" : " · Available"))
                                            color: "#718494"
                                            font.pixelSize: 10
                                        }
                                        Label {
                                            visible: window.showingUpdates
                                            text: source === "debian" ? "Version " + version : "Version details unavailable"
                                            color: "#9bd6cb"
                                            font.pixelSize: 10
                                        }
                                        Button {
                                            visible: window.showingUpdates
                                            enabled: !updateTransactionController.busy && !softwareTransactionController.busy && !flatpakTransactionController.busy
                                            text: "Update"
                                            onClicked: {
                                                window.selectedUpdate = {
                                                    name: name,
                                                    packageId: packageId,
                                                    source: source
                                                }
                                                updateConfirmation.open()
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
                                        Button {
                                            visible: !window.showingUpdates
                                            text: "Details"
                                            onClicked: {
                                                window.selectedApp = {
                                                    name: name,
                                                    summary: summary,
                                                    packageId: packageId,
                                                    version: version,
                                                    architecture: architecture,
                                                    origin: origin,
                                                    installed: installed,
                                                    source: source
                                                }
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
                            visible: window.activeCatalogModel.count === 0 && !window.activeCatalogModel.loading
                            text: window.showingUpdates ? "No application updates were found. Refresh to check again." : "No applications match that search. Try another name or category."
                            color: "#9aabba"
                            horizontalAlignment: Text.AlignHCenter
                            padding: 28
                        }
                    }
                }
            }

            Label {
                Layout.fillWidth: true
                text: window.showingUpdates ? "Update discovery · Debian APT and current-user Flatpak" : "Combined catalogue · Debian APT and Flatpak"
                color: "#728394"
                font.pixelSize: 10
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }

    Timer {
        id: searchTimer
        interval: 400
        repeat: false
        onTriggered: {
            if (window.showingUpdates)
                updateDiscoveryController.search(window.searchText)
            else
                unifiedCatalogModel.search(window.searchText)
        }
    }

    Dialog {
        id: updateConfirmation
        modal: true
        anchors.centerIn: Overlay.overlay
        title: "Apply this update?"
        standardButtons: Dialog.Yes | Dialog.No
        onAccepted: {
            if (window.selectedUpdate) {
                if (window.selectedUpdate.source === "flatpak")
                    updateTransactionController.updateFlatpakApp(window.selectedUpdate.packageId)
                else
                    updateTransactionController.updateDebianPackage(window.selectedUpdate.packageId)
            }
        }
        contentItem: Label {
            text: window.selectedUpdate ? (window.selectedUpdate.source === "flatpak"
                ? "Update " + window.selectedUpdate.name + " in your user account only? Flatpak may also update required user-scope dependencies."
                : "Update " + window.selectedUpdate.name + "? PackageKit will use its normal system permission prompt and may install required dependencies.") : ""
            color: "#c3ced8"
            wrapMode: Text.WordWrap
        }
    }

    Dialog {
        id: removeConfirmation
        modal: true
        anchors.centerIn: Overlay.overlay
        title: "Remove application?"
        standardButtons: Dialog.Yes | Dialog.No
        onAccepted: {
            if (window.selectedApp) {
                if (window.selectedApp.source === "flatpak")
                    flatpakTransactionController.removeForCurrentUser(window.selectedApp.packageId)
                else
                    softwareTransactionController.removeDebianPackage(window.selectedApp.packageId)
            }
        }
        contentItem: Label {
            text: window.selectedApp ? (window.selectedApp.source === "flatpak" ? "Remove " + window.selectedApp.name + " from your user account only? System-wide installations will remain untouched." : "Remove " + window.selectedApp.name + "? PackageKit will use its normal system permission prompt. Micorid Store will not automatically remove extra dependencies.") : ""
            color: "#c3ced8"
            wrapMode: Text.WordWrap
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
                text: window.selectedApp ? window.selectedApp.summary : ""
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
                    text: window.selectedApp ? "Package: " + window.selectedApp.packageId + "\nVersion: " + window.selectedApp.version + "\nArchitecture: " + window.selectedApp.architecture + "\nStatus: " + (window.selectedApp.installed ? "Installed" : "Available") : ""
                    color: "#9eafbd"
                    wrapMode: Text.WordWrap
                    font.pixelSize: 11
                    verticalAlignment: Text.AlignVCenter
                }
            }
            Label {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "flatpak"
                text: "Flatpak actions affect only applications installed for your current user. System-wide Flatpak applications are not changed."
                color: "#d4b18b"
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            Button {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "flatpak"
                enabled: !flatpakTransactionController.busy && !flatpakCatalogModel.loading && flatpakCatalogModel.errorMessage.length === 0 && window.selectedApp && (window.selectedApp.installed || window.selectedApp.origin.length > 0)
                text: window.selectedApp && window.selectedApp.installed ? "Remove for this user" : "Install for this user"
                onClicked: {
                    if (!window.selectedApp) return
                    if (window.selectedApp.installed)
                        removeConfirmation.open()
                    else
                        flatpakTransactionController.installForCurrentUser(window.selectedApp.origin, window.selectedApp.packageId)
                }
            }
            Label {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "flatpak" && !window.selectedApp.installed && window.selectedApp.origin.length === 0
                text: "This app has no available Flatpak source. Refresh the catalogue or choose another source."
                color: "#d4b18b"
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            Button {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "debian"
                enabled: !softwareTransactionController.busy
                text: window.selectedApp && window.selectedApp.installed ? "Remove application" : "Install application"
                onClicked: {
                    if (!window.selectedApp) return
                    if (window.selectedApp.installed)
                        removeConfirmation.open()
                    else
                        softwareTransactionController.installDebianPackage(window.selectedApp.packageId)
                }
            }
            Label {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "flatpak" && (flatpakTransactionController.busy || flatpakTransactionController.statusMessage.length > 0)
                text: flatpakTransactionController.statusMessage
                color: flatpakTransactionController.errorMessage.length > 0 ? "#e5a18c" : "#9bd6cb"
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            Label {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "flatpak" && flatpakTransactionController.errorMessage.length > 0
                text: flatpakTransactionController.errorMessage
                color: "#e5a18c"
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            Button {
                Layout.fillWidth: true
                visible: window.selectedApp && window.selectedApp.source === "flatpak" && flatpakTransactionController.busy && flatpakTransactionController.canCancel
                text: "Cancel Flatpak operation"
                onClicked: flatpakTransactionController.cancel()
            }
            Label {
                Layout.fillWidth: true
                visible: softwareTransactionController.busy || softwareTransactionController.statusMessage.length > 0
                text: softwareTransactionController.statusMessage
                color: softwareTransactionController.errorMessage.length > 0 ? "#e5a18c" : "#9bd6cb"
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            ProgressBar {
                Layout.fillWidth: true
                visible: softwareTransactionController.busy && softwareTransactionController.progress >= 0
                from: 0
                to: 100
                value: Math.max(0, softwareTransactionController.progress)
            }
            Label {
                Layout.fillWidth: true
                visible: softwareTransactionController.errorMessage.length > 0
                text: softwareTransactionController.errorMessage
                color: "#e5a18c"
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            Button {
                Layout.fillWidth: true
                visible: softwareTransactionController.busy && softwareTransactionController.canCancel
                text: "Cancel operation"
                onClicked: softwareTransactionController.cancel()
            }
        }
    }
}
