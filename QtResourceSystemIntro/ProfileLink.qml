import QtQuick
import QtQuick.Layouts

RowLayout {
    // 'property' in QML is needed for outer access (when this QML element is uesd in other files)
    // also, if CMakeLists.txt contains this file, we don't even need to import anything in other .qmls
    property string iconSource
    property string link
    property string label

    Image {
        id: icon
        source: iconSource
        Layout.preferredWidth: 50
        Layout.preferredHeight: 50
    }

    Text {
        id: hyperLinkText
        text: label
        font.pixelSize: 25
        // use font.family: to set up your own .ttf fonts from FontLoader
    }

    MouseArea {
        // bad practice of using 'anchors' within children of layouts, but anyway:
        anchors.fill: parent
        hoverEnabled: true // needed for onEntered, onExited, to detect mouse hover
        onClicked: Qt.openUrlExternally(link)
        onEntered: hyperLinkText.color = "blue" // onEntered means on mouse cursor entering
        onExited: hyperLinkText.color = "black" // onExit menas on mouse cursour exiting
    }
}
