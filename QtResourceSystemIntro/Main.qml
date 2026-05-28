import QtQuick
import QtQuick.Layouts

Window {
    id: root
    width: 750
    height: 700
    visible: true
    title: qsTr("Profile Overview")

    RowLayout {
        id: container
        anchors.fill: parent

        ColumnLayout {
            Layout.preferredWidth: parent.width / 2

            Image {
                Layout.alignment: Qt.AlignRight
                source: "qrc:/avatars/assets/profile_avatar.png" // referencing resource from RCC

                Layout.preferredWidth: 250
                Layout.preferredHeight: 250
            }
        }

        // in order not to repeat QML elements, divide them into different .qml files and then import for re-usage
        ColumnLayout {
            Layout.preferredWidth: parent.width / 2

            ProfileLink {
                iconSource: "qrc:/icons/assets/telegram_icon.png"
                link: "https://web.telegram.org/k/#@frikunderbugs"
                label: "Telegram"
            }

            ProfileLink {
                iconSource: "qrc:/icons/assets/whatsapp_icon.png"
                link: "https://www.youtube.com/@VoiceOfReason-foreal"
                label: "YouTube"
            }
        }
    }
}
