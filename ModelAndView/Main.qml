import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import ModelAndView 1.0 // (qml module URI to retrieve QML_ELEMENT types, such as 'ContactsModel' from 'ContactsModel.h')

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    // our c++-based data model instance of ContactsModel QML type, inheriting from QAbstractListModel
    ContactsModel {
        id: contactsData
    }

    ColumnLayout {
        // by default it's example of QML Model ListModel from CustomDataset.qml, but we'll also show here the C++ custom model!
        ListExample {
            model: contactsData

        }

        Button {
            text: "Add empty row"
            onClicked: contactsData.appendEmptyRow()
        }

        // GridExample {
        //     model: contactsData
        // }
    }
}
