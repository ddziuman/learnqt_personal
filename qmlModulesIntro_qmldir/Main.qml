import QtQuick
import StyleModule 1.0 // (our QtCreator is confused with importing modules, we'll need to fix it separately, but it should work)
// (editor tooling, in order to hide warnings, has to see QML_IMPORT_PATH variable in CMakeLists.txt, but project builds even with this warning!)
// especially confusing and errornuous it will become with versioning (be careful with cmakelists.txt, qmldir-s and .qmls to stay synchornized, and also don't forget to add extra stuff)
import Components.ButtonsModule 1.0


Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    // example of using CustomButton for creating custom buttons (a lot of properties have to be specified manually)
    // CustomButton {
    //     anchors {
    //         left: parent.left
    //         top: parent.top
    //         leftMargin: 30
    //         topMargin: 30
    //     }

    //     btnWidth: 300
    //     btnHeight: 80
    //     bgColor: "red"
    //     textColor: "white"
    //     text: "Click me"

    //     // this onClicked is custom auto-generated slot property for custom 'signal clicked()' from CustomButton QML object type
    //     onClicked: console.log("CLICKED")
    // }

    // [column is basically a simpler version of ColumnLayout]
    Column {
        spacing: 10
        anchors.centerIn: parent

        // examples of using components, that base on CustomButton (PrimaryButton, SecondaryButton, DangerButton).
        // [some color properties are already set up for them]
        PrimaryButton {
            btnWidth: 200
            btnHeight: 40
            text: "Click me (primary)"

            // [custom 'signal clicked()' generated slot 'onClicked()']
            onClicked: {
                console.log("[Click] PrimaryButton")
            }
        }

        SecondaryButton {
            btnWidth: 200
            btnHeight: 40
            text: "Click me (secondary)"

            // [custom 'signal clicked()' generated slot 'onClicked()']
            onClicked: {
                console.log("[Click] SecondaryButton")
            }
        }

        DangerButton {
            btnWidth: 200
            btnHeight: 40
            text: "Click me (danger!!!)"

            // [custom 'signal clicked()' generated slot 'onClicked()']
            onClicked: {
                console.log("[Click] DangerButton")
            }
        }
    }

    Rectangle {
        id: _background
        z: -100
        anchors.fill: parent
        color: Styles.backgroundColor // using qml object from 'StyleModule', the name is "Styles"
    }
}
