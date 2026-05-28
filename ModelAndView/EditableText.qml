import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

RowLayout {
    required property string field; // will be bound to the corresponding textual property from data model

    Text {
        id: nameText
        font.pointSize: 16
        // basic visibility switching (empty/non-empty) If not empty - show Text by default
        visible: field.length !== 0
        text: field

        MouseArea {
            anchors.fill: nameText
            onClicked: {
                nameText.visible = false;
                nameEditField.visible = true;
                // also would be nice to make mouse 'focused' and selected the corresponding TextField
                nameEditField.forceActiveFocus();
                nameEditField.selectAll();
            }
        }
    }

    TextField {
        id: nameEditField
        // basic visibility switching (empty/non-empty) If empty -- show TextField for editing by default
        visible: field.length === 0
        text: field

        onEditingFinished: {
            if (text.length !== 0) {
                field = text        // QAbstractItemModel::setData() is going to be called there
                nameText.visible = true;
                nameEditField.visible = false;
            }
        }
    }
}
