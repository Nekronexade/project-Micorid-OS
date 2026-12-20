import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import SddmComponents 2.0

Rectangle {
    id: root
    width: 1920
    height: 1080
    color: "#0B1420"

    property string loginError: ""
    property bool authenticating: false

    Image {
        anchors.fill: parent
        source: "/usr/share/wallpapers/MicoridHorizon/contents/images/micorid-horizon-login-1920x1080.jpg"
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
        cache: true
    }

    Rectangle {
        anchors.fill: parent
        color: "#0B1420"
        opacity: 0.42
    }

    ColumnLayout {
        anchors.centerIn: parent
        width: Math.min(parent.width - 48, 420)
        spacing: 18

        Image {
            Layout.alignment: Qt.AlignHCenter
            source: "/usr/share/micorid-horizon/identity/micorid-horizon-boot-logo.svg"
            sourceSize.width: 88
            sourceSize.height: 88
            fillMode: Image.PreserveAspectFit
            Layout.preferredWidth: 88
            Layout.preferredHeight: 88
        }

        Label {
            Layout.fillWidth: true
            text: "Micorid OS"
            color: "#F4F1E8"
            font.pixelSize: 30
            font.weight: Font.DemiBold
            horizontalAlignment: Text.AlignHCenter
        }

        Label {
            Layout.fillWidth: true
            text: "Welcome back"
            color: "#C1CDD0"
            font.pixelSize: 15
            horizontalAlignment: Text.AlignHCenter
        }

        ComboBox {
            id: userBox
            Layout.fillWidth: true
            model: userModel
            textRole: "name"
            currentIndex: {
                for (var i = 0; i < userModel.count; ++i) {
                    if (userModel.data(userModel.index(i, 0), Qt.UserRole + 1) === userModel.lastUser)
                        return i
                }
                return userModel.count > 0 ? 0 : -1
            }
            editable: true
            enabled: !root.authenticating
            Accessible.name: "User name"
        }

        TextField {
            id: passwordField
            Layout.fillWidth: true
            placeholderText: "Password"
            echoMode: TextInput.Password
            enabled: !root.authenticating
            focus: true
            selectByMouse: true
            Accessible.name: "Password"
            onAccepted: loginButton.clicked()
        }

        ComboBox {
            id: sessionBox
            Layout.fillWidth: true
            model: sessionModel
            textRole: "name"
            currentIndex: sessionModel.lastIndex
            enabled: !root.authenticating && sessionModel.count > 1
            Accessible.name: "Desktop session"
        }

        Label {
            Layout.fillWidth: true
            visible: root.loginError.length > 0
            text: root.loginError
            color: "#FFB4AB"
            wrapMode: Text.Wrap
            horizontalAlignment: Text.AlignHCenter
            Accessible.live: Accessible.Polite
        }

        Button {
            id: loginButton
            Layout.fillWidth: true
            text: root.authenticating ? "Signing in…" : "Sign in"
            enabled: !root.authenticating && userBox.editText.trim().length > 0
                     && passwordField.text.length > 0 && sessionBox.currentIndex >= 0
            onClicked: {
                root.loginError = ""
                root.authenticating = true
                sddm.login(userBox.editText.trim(), passwordField.text, sessionBox.currentIndex)
            }
        }
    }

    Connections {
        target: sddm
        function onLoginFailed() {
            root.authenticating = false
            root.loginError = "Sign-in failed. Check your details and try again."
            passwordField.text = ""
            passwordField.forceActiveFocus()
        }
        function onLoginSucceeded() {
            root.authenticating = false
        }
    }

    Component.onCompleted: {
        if (userBox.editText.length === 0 && userModel.lastUser)
            userBox.editText = userModel.lastUser
        passwordField.forceActiveFocus()
    }
}
