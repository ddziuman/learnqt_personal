import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// an example of one of the standard views ListView for the data from model
ListView {
    id: list
    width: 300
    height: 200
    spacing: 5


    // // (removing default from there, in order to pass it from the parent, as C++ custom model)
    // model: CustomDataset {}

    // 'delegate' is a template object that is displayed for every ListElement from ListModel
    // [the visual representation of an element is here, this is what on the screen]
    // there's also 'index' property accessible from this delegate template
    delegate: Frame {
        width: list.width
        RowLayout {
            anchors.fill: parent

            RowLayout {
                Layout.alignment: Qt.AlignHCenter

                EditableText {
                    field: name // binding
                }

                Text {
                    text: " : "
                    font.pointSize: 16
                }

                EditableText {
                    field: email
                }
            }

            Button {
                Layout.alignment: Qt.AlignRight
                text: "-"
                onClicked: {
                    list.model.removeAt(model.row);
                }
                font.pointSize: 20
            }
        }

        // Text {
        //     // properties from data model rows are available here: ('name', 'email') [in case of custom models -- due to 'roles' mapping]
        //     text: name + ": " + email
        //     font.pointSize: 16
        //     anchors.centerIn: parent
        // }
    }

    // [header as top part of visual representation for ListView]
    header: Rectangle {
        width: parent.width
        height: 30
        color: "red"

        Text {
            text: "Contacts list"
            color: "white"
            font.pointSize: 18
            anchors.horizontalCenter: parent.horizontalCenter
        }
    }

    // [footer as bottom part of visual representation for ListView]
    footer: Rectangle {
        width: parent.width
        height: 20
        color: "red"
        z: 10
    }
    // places footer as overlay (always visible at the obttom no matter what)
    footerPositioning: ListView.OverlayFooter
}

