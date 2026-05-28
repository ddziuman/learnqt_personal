import QtQuick

GridView {
    width: 200
    height: 300

    // (removing default from there, in order to pass it from the parent, as C++ custom model)
    // model: CustomDataset {}

    delegate: Column {
        Text {
            text: name
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Text {
            text: email
            anchors.horizontalCenter: parent.horizontalCenter
        }
    }
}
