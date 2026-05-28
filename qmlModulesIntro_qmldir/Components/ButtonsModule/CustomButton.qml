import QtQuick

Item {
    // is it really a good idea to give 'root' id here? it seems that 'id shadowing' works there, and this id is purely for this root
    id: root

    width: btnWidth
    height: btnHeight

    property alias btnWidth: rect.width     // 'property alias' is used for two-way property binding (notice that we have 'btnWidth' as variable and 'rect.width' as variable)
    property alias btnHeight: rect.height
    property alias bgColor: rect.color
    property alias textColor: sharedAlias.color
    Rectangle {id: sharedAlias}

    property alias text: buttonText.text

    signal clicked() // needed so we can work with onClicked slot in Main.qml to handle click event? (notice this is a custom signal, not present in our custom QML type by default)
    // [the onClicked() slot property for this CustomButton is automatically generated]

    property color storedBgColor
    property color storedTextColor
    Component.onCompleted: {
        storedBgColor = bgColor
        storedTextColor = textColor // textColor is going to be changing, while initial colors are going to stay cached
    }

    Rectangle {
        id: rect
        radius: 10
        border.width: 2
        border.color: sharedAlias.color

        Text {
            id: buttonText
            anchors.centerIn: parent
            font.bold: true
            font.pixelSize: rect.height - 20
            color: sharedAlias.color
        }

        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            // QML-onClciked is a javascript signal handler (callback) for the click() signal
            // emitting 'signal clicked()' for others (onClicked there: slot for internal 'clicked' signal from MouseArea, not our 'clicked' signal from the custom type!)
            onClicked: root.clicked()
            onEntered: {
                root.bgColor = storedTextColor
                root.textColor = storedBgColor
            }
            onExited: {
                root.bgColor = storedBgColor
                root.textColor = storedTextColor
            }
        }
    }
}
