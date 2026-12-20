import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Dialogs
import org.kde.kirigami as Kirigami
import org.kde.kirigami.layouts as KirigamiLayouts
import org.kde.kcmutils as KCMUtils

KCMUtils.SimpleKCM {
    id: root

    property var paletteState: ({})
    property var presetMap: ({})
    property string selectedWallpaper: ""
    property string notice: ""
    property bool busy: false

    function refreshState() {
        paletteState = kcm.currentState()
        presetMap = kcm.presets()
    }

    function colorToHex(value) {
        function channel(component) { return Math.round(component * 255).toString(16).padStart(2, "0") }
        return "#" + channel(value.r) + channel(value.g) + channel(value.b)
    }

    function finish(message) {
        busy = false
        notice = message || qsTr("Horizon appearance updated.")
        refreshState()
    }

    Component.onCompleted: refreshState()

    KirigamiLayouts.FormLayout {
        Controls.Label {
            KirigamiLayouts.FormData.label: qsTr("Colour source")
            text: qsTr("Choose how Micorid Horizon creates its accent palette.")
            wrapMode: Text.WordWrap
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Default")
            text: qsTr("Midnight Aurora")
            icon.name: "preferences-desktop-theme"
            enabled: !root.busy
            onClicked: {
                root.busy = true
                root.finish(kcm.applyDefault())
            }
        }

        Controls.ComboBox {
            id: presetPicker
            KirigamiLayouts.FormData.label: qsTr("Presets")
            model: [
                { text: qsTr("Midnight Aurora"), value: "midnight-aurora" },
                { text: qsTr("Warm Pearl"), value: "warm-pearl" },
                { text: qsTr("Copper Night"), value: "copper-night" },
                { text: qsTr("Ocean Glass"), value: "ocean-glass" },
                { text: qsTr("Violet Dusk"), value: "violet-dusk" }
            ]
            textRole: "text"
            valueRole: "value"
            enabled: !root.busy
            onActivated: function(index) {
                root.busy = true
                root.finish(kcm.applyPreset(currentValue))
            }
        }

        Controls.TextField {
            id: accentField
            KirigamiLayouts.FormData.label: qsTr("Manual accent")
            placeholderText: "#4E91C4"
            text: root.paletteState.accent || ""
            enabled: !root.busy
            maximumLength: 7
        }

        Row {
            KirigamiLayouts.FormData.label: qsTr("Accent preview")
            spacing: Kirigami.Units.smallSpacing

            Rectangle {
                width: 48
                height: 30
                radius: 8
                color: /^#?[0-9A-Fa-f]{6}$/.test(accentField.text)
                    ? (accentField.text.charAt(0) === "#" ? accentField.text : "#" + accentField.text)
                    : (root.paletteState.accent || "#4E91C4")
                border.color: Kirigami.Theme.disabledTextColor
            }

            Controls.Button {
                text: qsTr("Choose colour…")
                enabled: !root.busy
                onClicked: colourDialog.open()
            }
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Apply colour")
            text: qsTr("Apply manual accent")
            enabled: !root.busy && accentField.text.length >= 6
            onClicked: {
                root.busy = true
                root.finish(kcm.applyManual(accentField.text))
            }
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Wallpaper")
            text: root.selectedWallpaper ? root.selectedWallpaper.split("/").pop() : qsTr("Choose wallpaper…")
            icon.name: "image-x-generic"
            enabled: !root.busy
            onClicked: wallpaperDialog.open()
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Wallpaper colours")
            text: qsTr("Extract and apply")
            enabled: !root.busy && root.selectedWallpaper.length > 0
            onClicked: {
                root.busy = true
                root.finish(kcm.applyWallpaper(root.selectedWallpaper))
            }
        }

        Controls.Switch {
            KirigamiLayouts.FormData.label: qsTr("Automatic updates")
            text: qsTr("Adapt when the desktop wallpaper changes (wallpaper mode only)")
            checked: !!root.paletteState.auto_update
            enabled: !root.busy && root.paletteState.mode === "wallpaper"
            onToggled: {
                root.busy = true
                root.finish(kcm.setAutoUpdate(checked))
            }
        }

        Controls.Label {
            KirigamiLayouts.FormData.label: qsTr("Current mode")
            text: (root.paletteState.mode || "default") + (root.paletteState.auto_update ? qsTr(" · automatic") : "")
        }

        Controls.Label {
            KirigamiLayouts.FormData.label: qsTr("Status")
            visible: root.notice.length > 0 || !!root.paletteState.error
            text: root.paletteState.error || root.notice
            color: root.paletteState.error ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.textColor
            wrapMode: Text.WordWrap
        }
    }

    ColorDialog {
        id: colourDialog
        title: qsTr("Choose a Horizon accent colour")
        onAccepted: accentField.text = root.colorToHex(selectedColor).toUpperCase()
    }

    FileDialog {
        id: wallpaperDialog
        title: qsTr("Choose a wallpaper image")
        nameFilters: [qsTr("Images") + " (*.png *.jpg *.jpeg *.webp *.bmp)"]
        fileMode: FileDialog.OpenFile
        onAccepted: root.selectedWallpaper = selectedFile.toString()
    }
}
