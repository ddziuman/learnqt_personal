#include <NotesModel.h>

NotesModel::NotesModel(QObject* parent)
    : QAbstractListModel(parent) {
}
int NotesModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return m_notes.size();
}

QVariant NotesModel::data(const QModelIndex& index, int role) const {
    const int row {index.row()};
    if (!index.isValid() || !isValidRow(row)) {
        return QVariant(false);
    }

    const Note& note = m_notes[row];
    switch (role) {
    case TitleRole:
        return note.title;
    case ContentRole:
        return note.content;
    case TimestampRole:
        return note.timestamp.toString("dd.MM.yyyy HH:mm");
    default:
        return QVariant(false);
    }
}

bool NotesModel::setData(const QModelIndex& index, const QVariant& value, int role) {
    const int row {index.row()};
    if (!index.isValid() || !isValidRow(row)) {
        return false;
    }

    Note& note = m_notes[row];
    QList<int> changedRoles;
    switch (role) {
    case TitleRole: {
        const QString newTitle = value.toString();
        if (note.title == newTitle)
            return false;
        note.title = newTitle;
        touch(note);
        changedRoles = {TitleRole, TimestampRole};
        break;
    }
    case ContentRole: {
        const QString newContent = value.toString();
        if (note.content == newContent)
            return false;
        note.content = newContent;
        touch(note);
        changedRoles = {ContentRole, TimestampRole};
        break;
    }
    default:
        return false;
    }
    emit dataChanged(index, index, changedRoles);
    return true;
}

QHash<int, QByteArray> NotesModel::roleNames() const {
    return {{TitleRole, "title"}, {ContentRole, "content"}, {TimestampRole, "timestamp"}};
}

int NotesModel::count() const {
    return rowCount();
}
void NotesModel::addNote(const QString& title) {
    const int row = m_notes.size();
    beginInsertRows(QModelIndex(), row, row);
    QString finalTitle = title.trimmed();
    if (finalTitle.isEmpty())
        finalTitle = tr("Новая заметка");
    m_notes.push_back({finalTitle, QString(), QDateTime::currentDateTime()});
    endInsertRows();
    emit countChanged();
}

void NotesModel::removeNote(int index) {
    if (!isValidRow(index))
        return;
    beginRemoveRows(QModelIndex(), index, index);
    m_notes.removeAt(index);
    endRemoveRows();
    emit countChanged();
}

// these 2 update functions don't have to be (look at contactsModel example!)
void NotesModel::updateNote(int index, const QString& newContent) {
    setData(this->index(index, 0), newContent, ContentRole);
}

void NotesModel::updateTitle(int index, const QString& newTitle) {
    setData(this->index(index, 0), newTitle, TitleRole);
}

QVariantMap NotesModel::get(int index) const {
    if (!isValidRow(index)) {
        return {};
    }

    const Note& note = m_notes[index];
    return {{"title", note.title},
            {"content", note.content},
            {"timestamp", note.timestamp.toString("dd.MM.yyyy HH:mm")}};
}

bool NotesModel::isValidRow(int row) const {
    return row >= 0 && row < m_notes.size();
}

// rename touch! (unintuitive)
void NotesModel::touch(Note& note) {
    note.timestamp = QDateTime::currentDateTime();
}