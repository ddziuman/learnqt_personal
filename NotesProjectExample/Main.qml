import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import NotesProjectExample 1.0

ApplicationWindow {
    id: window
    width: 1100
    height: 720
    visible: true
    title: qsTr("Simple Notes")

    NotesModel {
        id: notesModel
    }

    SplitView {
        anchors.fill: parent

        Pane {
            SplitView.preferredWidth: 340
            SplitView.minimumWidth: 260
            palette.window: "#758abd"

            ColumnLayout {
                anchors.fill: parent
                spacing: 12

                Label {
                    text: qsTr("Заметки: %L1").arg(notesModel.count)
                    font.pixelSize: 22
                    font.bold: true
                }

                ListView {
                    id: notesList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 8
                    model: notesModel

                    delegate: Rectangle {
                        required property int index
                        required property string title
                        required property string content
                        required property string timestamp

                        width: ListView.view.width
                        height: 86
                        radius: 14
                        border.width: 3
                        border.color: ListView.isCurrentItem ? "#3b82f6" : "#d1d5db"
                        color: ListView.isCurrentItem ? "#eff6ff" : "#ffffff"

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 12
                            spacing: 4

                            Label {
                                text: title.length > 0 ? title : qsTr("Без названия")
                                font.bold: true
                                elide: Text.ElideRight
                                Layout.fillWidth: true
                            }

                            Label {
                                text: content.length > 0 ? content : qsTr("Пустая заметка")
                                color: "#6b7280"
                                elide: Text.ElideRight
                                Layout.fillWidth: true
                            }

                            Label {
                                text: timestamp
                                color: "#9ca3af"
                                font.pixelSize: 12
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: notesList.currentIndex = index
                        }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true

                    Button {
                        text: qsTr("Новая заметка")
                        Layout.fillWidth: true
                        onClicked: {
                            notesModel.addNote(qsTr("Новая заметка"))
                            notesList.currentIndex = notesModel.count - 1
                            titleField.forceActiveFocus()
                            titleField.selectAll()
                        }
                    }

                    Button {
                        text: qsTr("Удалить")
                        enabled: notesList.currentIndex >= 0
                        onClicked: {
                            const removedRow = notesList.currentIndex
                            notesModel.removeNote(removedRow)
                            if (notesModel.count === 0) {
                                notesList.currentIndex = -1
                            } else {
                                notesList.currentIndex = Math.min(removedRow, notesModel.count - 1)
                            }
                        }
                    }
                }
            }
        }

        Pane {
            SplitView.fillWidth: true
            palette.window: "#dce5f7"

            ColumnLayout {
                anchors.fill: parent
                spacing: 12

                Label {
                    text: notesList.currentIndex >= 0 ? qsTr("Редактор заметки") : qsTr("Выберите заметку слева")
                    font.pixelSize: 22
                    font.bold: true
                }

                TextField {
                    id: titleField
                    Layout.fillWidth: true
                    text: notesList.currentItem ? notesList.currentItem.title : ""
                    enabled: notesList.currentIndex >= 0
                    placeholderText: qsTr("Название")
                    onTextChanged: {
                        if (notesList.currentIndex >= 0) {
                            notesModel.updateTitle(notesList.currentIndex, text)
                        }
                    }
                }

                TextArea {
                    id: contentArea
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    text: notesList.currentItem ? notesList.currentItem.content : ""
                    enabled: notesList.currentIndex >= 0
                    placeholderText: qsTr("Текст заметки")
                    wrapMode: TextEdit.Wrap
                    selectByMouse: true
                    onTextChanged: {
                        if (notesList.currentIndex >= 0) {
                            notesModel.updateNote(notesList.currentIndex, text)
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        if (notesModel.count === 0)
            notesModel.addNote(qsTr("Новая заметка"))
        notesList.currentIndex = notesModel.count > 0 ? 0 : -1
    }
}