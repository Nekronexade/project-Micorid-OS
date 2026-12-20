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
    property var previewPalette: ({})
    property string selectedWallpaper: ""
    property string selectedPreset: "midnight-aurora"
    property string notice: ""
    property bool busy: false
    property bool wallpaperPreviewReady: false

    function colorToHex(value) {
        function channel(component) {
            return Math.round(component * 255).toString(16).padStart(2, "0")
        }
        return "#" + channel(value.r) + channel(value.g) + channel(value.b)
    }

    function refreshState() {
        paletteState = kcm.currentState()
        presetMap = kcm.presets()
        if (paletteState.accent) {
            previewPalette = kcm.previewAccent(paletteState.accent)
        }
        if (paletteState.preset) {
            selectedPreset = paletteState.preset
        }
    }

    function finish(message) {
        busy = false
        notice = message || qsTr("Horizon appearance updated.")
        refreshState()
    }

    function previewAccent(value) {
        wallpaperPreviewReady = false
        if (/^#?[0-9A-Fa-f]{6}$/.test(value)) {
            previewPalette = kcm.previewAccent(value)
            notice = previewPalette.error || qsTr("Preview only. Apply to change your desktop.")
        }
    }

    function previewWallpaper() {
        if (selectedWallpaper.length > 0) {
            previewPalette = kcm.previewWallpaper(selectedWallpaper)
            wallpaperPreviewReady = !previewPalette.error
            notice = previewPalette.error || qsTr("Wallpaper preview ready. Apply when satisfied.")
        }
    }

    Component.onCompleted: refreshState()

    KirigamiLayouts.FormLayout {
        Controls.Label {
            KirigamiLayouts.FormData.label: qsTr("Colour source")
            text: qsTr("Choose a palette source. Previews do not change your desktop.")
            wrapMode: Text.WordWrap
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Default")
            text: qsTr("Use Midnight Aurora")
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
                root.selectedPreset = currentValue
                root.previewAccent(root.presetMap[currentValue])
            }
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Apply preset")
            text: qsTr("Apply selected preset")
            enabled: !root.busy && root.selectedPreset.length > 0
            onClicked: {
                root.busy = true
                root.finish(kcm.applyPreset(root.selectedPreset))
            }
        }

        Controls.TextField {
            id: accentField
            KirigamiLayouts.FormData.label: qsTr("Manual accent")
            placeholderText: "#4E91C4"
            text: root.paletteState.accent || ""
            enabled: !root.busy
            maximumLength: 7
            onTextEdited: root.previewAccent(text)
        }

        Row {
            KirigamiLayouts.FormData.label: qsTr("Accent colour")
            spacing: Kirigami.Units.smallSpacing

            Rectangle {
                width: 48
                height: 30
                radius: 8
                color: root.previewPalette.accent || root.paletteState.accent || "#4E91C4"
                border.color: Kirigami.Theme.disabledTextColor
            }

            Controls.Button {
                text: qsTr("Choose…")
                enabled: !root.busy
                onClicked: colourDialog.open()
            }
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Manual colour")
            text: qsTr("Apply manual accent")
            enabled: !root.busy && /^#?[0-9A-Fa-f]{6}$/.test(accentField.text)
            onClicked: {
                root.busy = true
                root.finish(kcm.applyManual(accentField.text))
            }
        }

        Row {
            KirigamiLayouts.FormData.label: qsTr("Palette preview")
            spacing: Kirigami.Units.smallSpacing

            Repeater {
                model: [
                    { role: "canvas", label: qsTr("Canvas") },
                    { role: "surface", label: qsTr("Surface") },
                    { role: "accent", label: qsTr("Accent") },
                    { role: "on_accent", label: qsTr("Text") }
                ]
                delegate: Column {
                    spacing: 3
                    Rectangle {
                        width: 42
                        height: 28
                        radius: 6
                        color: root.previewPalette[modelData.role] || Kirigami.Theme.backgroundColor
                        border.color: Kirigami.Theme.disabledTextColor
                    }
                    Controls.Label {
                        text: modelData.label
                    }
                }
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
            KirigamiLayouts.FormData.label: qsTr("Preview wallpaper")
            text: qsTr("Extract preview colours")
            enabled: !root.busy && root.selectedWallpaper.length > 0
            onClicked: root.previewWallpaper()
        }

        Controls.Button {
            KirigamiLayouts.FormData.label: qsTr("Apply wallpaper")
            text: qsTr("Apply wallpaper palette")
            enabled: !root.busy && root.selectedWallpaper.length > 0 && root.wallpaperPreviewReady && !root.previewPalette.error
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
            visible: root.notice.length > 0 || !!root.paletteState.error || !!root.previewPalette.error
            text: root.paletteState.error || root.previewPalette.error || root.notice
            color: root.paletteState.error || root.previewPalette.error ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.textColor
            wrapMode: Text.WordWrap
        }
    }

    ColorDialog {
        id: colourDialog
        title: qsTr("Choose a Horizon accent colour")
        onAccepted: {
            accentField.text = root.colorToHex(selectedColor).toUpperCase()
            root.previewAccent(accentField.text)
        }
    }

    FileDialog {
        id: wallpaperDialog
        title: qsTr("Choose a wallpaper image")
        nameFilters: [qsTr("Images") + " (*.png *.jpg *.jpeg *.webp *.bmp)"]
        fileMode: FileDialog.OpenFile
        onAccepted: {
            root.selectedWallpaper = selectedFile.toString()
            root.previewWallpaper()
        }
    }
}
