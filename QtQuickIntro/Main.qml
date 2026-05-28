import QtQuick
import QtQuick.Dialogs  // OS-specific file-picking dialog window
import QtQuick.Layouts  // convenient items arrangement in UI ('column', 'horizontal', 'flex', 'grid' layouts, etc.)
import QtQuick.Controls // buttons, dropdown lists (not the custom ones, but provided by QtQuick)
import QtQuick.Controls.Material // for the beaity of application (some styles for controls)
// import QtCustomLogsFilter // a custom Singleton for LogsFilter access in QML [for non-macro Singleton exposure C++/QML integration, b)]
import QtQuickIntro 1.0 // needed for b) macro-exposed Singleton of LogsFilter   c) macro-exposed non-singleton instantiable qml object type of LogsFilter

Window {
    id: root
    width: 700
    height: 500
    visible: true
    title: qsTr("Logs filter")

    // Text {
    //     // [it is not exactly obvious for reader of this QML where MyMessage came from]
    //     text: MyMessage // 'MyMessage' is like variable, accessible from QML root context
    //     font.pixelSize: 30
    //     anchors.centerIn: parent
    // }

    // two instances of 'instantiable QML object type' based on LogsFilter class (basically, 2 instances of the class)
    // this approach (similar to b) macro-exposed Singleton) is tooling-friendly
    // For non-singleton 'instantiable QML object type', when needing NON-DEFAULT constructor, we can just provide constructor overload,
    // no static functions returning instances are needed!
    // RULE OF THUMB: for qml-instantiables, prefer always having the default constructor to avoid problems!
    LogsFilter {
        id: logsFilter1
        filePath: "path1"
    }

    LogsFilter {
        id: logsFilter2
        filePath: "path2" // we can provide default values for properties, because of the setter in class
    }

    // global column layout
    ColumnLayout {
        spacing: 12
        anchors.fill: parent
        anchors.margins: 20

        // - thin line around inputs
        // -
        GroupBox {
            id: form
            title: "Logs Filter"
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            font.bold: true

            ColumnLayout {
                spacing: 10
                Layout.fillWidth: true

                RowLayout {
                    Label {
                        text: "File: "
                        font.pixelSize: 14
                    }

                    TextField {
                        id: selectedFilename
                        text: logsFilter1.fileName // filter integration from C++ [calls bound getter in Q_PROPERTY]
                        readOnly: true
                        Layout.fillWidth: true
                    }

                    Button {
                        text: "Select File"
                        onClicked: fileDialog.open()
                    }

                    FileDialog {
                        id: fileDialog
                        title: "Select a log file (test)"
                        onAccepted: { // [JS will be replaced with C++ setter to the bound Q_PROPERTY?]
                            let filePath = fileDialog.selectedFile.toString();
                            // C++ can integrate in JS:
                            logsFilter1.filePath = filePath; // implicitly calls the setter 'setFilePath' from Q_PROPERTY
                        }
                    }
                }

                RowLayout {
                    Label {
                        text: "Type: "
                        font.pixelSize: 14
                    }

                    // a basic dropdown list from QtQuick.Controls
                    ComboBox {
                        id: logTypeSelect
                        model: ["INFO", "ERROR", "WARNING"]
                        Layout.fillWidth: true
                    }
                }
            }
        }

        Button {
            id: searchButton
            text: "Search Logs of Type"
            Layout.alignment: Qt.AlignCenter
            Material.background: Material.Yellow
            onClicked:
                // using Q_INVOKABLE 'searchLogs' as handler in onClicked for the button click event
                logsFilter1.searchLogs(logTypeSelect.currentText)
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            border.color: "#b0bec5"
            border.width: 1
            radius: 8
            clip: true // 'clip' is hiding elements underneath when scrolling (they are still here, just not visible)
                       // recommended for lists

            // adds 'scrollability'? typing/holding/scrolling/dragging items a list
            Flickable {
                anchors.fill: parent
                contentHeight: resultLogs.contentHeight
                clip: true

                TextEdit {
                    id: resultLogs
                    text: logsFilter1.filteredLogs
                    wrapMode: TextArea.WordWrap
                    readOnly: true
                    padding: 10
                    font.pixelSize: 14
                }
            }
        }
    }
}
























// Window {
//     width: 640
//     height: 480
//     visible: true
//     title: qsTr("Hello World")

//     Text {
//         // visual representation properties (there are also a lot of default ones)
//         text: "Welcome to Qt Quick!"
//         font.pixelSize: 24

//         // anchors (anchor lines) is the modern way of positioning+sizing parent-child UI elements.
//         // each UI element has 4 anchors (basically, the 4 sides) Then, if set, anchors are uesd to POSITION elements within parent
//         // based on other top-level anchors and raw values ('anchoring' to the side basically means sticking to this side by some axis)
//         // of course, internally 'anchors' are interpreted as real X/Y positions, with width/height, etc., for the lower-level graphic APIs
//         // which Qt uses in QtGUI (for drawing, rendering windows, geometry, etc.)
//         anchors.top: parent.top
//         anchors.topMargin: 20
//         anchors.horizontalCenter: parent.horizontalCenter
//     }

//     Text {
//         // IDs are needed for components, that are going to have relationships with other components (like, let others change their properties)
//         // We can access IDs through other QML elements or use the 'id' for C++ integration of this exact element?
//         id: welcomeMessage
//         text: "This text is going to be modified (look, there's button below!)"
//         font.pixelSize: 20
//         anchors.centerIn: parent
//     }

//     // unfortunately, there's no direct 'button' visual element in QtQuick, so we'd style Rectangle
//     // (this is not clickable yet, it's just a visual element)
//     Rectangle {
//         width: 150
//         height: 40
//         color: "blue"
//         radius: 8
//         anchors.horizontalCenter: parent.horizontalCenter;
//         anchors.bottom: parent.bottom
//         anchors.bottomMargin: 20

//         Text {
//             text: "Don't click me!"
//             color: "white"
//             font.pixelSize: 18
//             anchors.centerIn: parent
//         }

//         // this is basic on-click event tracker (now the button is clickable)
//         MouseArea {
//             // (.fill means "take up all the space of the parent")
//             anchors.fill: parent
//             onClicked: {
//                 // onClicked handler is done in some basic JavaScript:
//                 // (although it is NOT RECOMMENDED to do any JS signal handling through QML and rely on QML completely, to avoid JS dependency!)
//                 const a = 32;
//                 welcomeMessage.text = `You clicked the button! Here's your number lol: ${a}`;
//                 console.log("CLICK");
//             }
//         }
//     }
// }
