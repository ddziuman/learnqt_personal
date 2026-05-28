#include "ContactsModel.h"
#include <QByteArray>
#include <QDebug>
#include <QHash>
#include <QModelIndex>

ContactsModel::ContactsModel(QObject* parent)
    : QAbstractListModel {parent} {
    m_items = std::vector<Contact> {{QStringLiteral("John"), QStringLiteral("john0@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john1@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john2@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john3@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john4@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john5@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john7@gmail.com")},
                                    {QStringLiteral("John"), QStringLiteral("john8@gmail.com")}};

    // (here we could also do some interaction with Data API (like specific class to work with database, maybe HTTP, or files, etc.),
    // to get the data in the model
}

// "row" is basically one entry of our data, one list item
// We only need to display certain amount of rows, so this function is used to determine how many items need to be displayed
int ContactsModel::rowCount(const QModelIndex& parent) const {
    qDebug() << "rowCount() is called";
    return m_items.size();
}

// [gives ability to views to retrieve data properties by 'role' from 'index' data row]
QVariant ContactsModel::data(const QModelIndex& index, int role) const {
    // QModelIndex gives information about which "row" (data element) is accessed
    // 'role' gives information about which property is being accessed (roles are mapped to data structure properties)

    // this is needed because of how Qt view 'clears' data from unneeded records, when user doesn't see them
    // [sometimes Qt might provide invalid ID, so better to check it here]
    if (!index.isValid()) {
        return QVariant(false);
    }

    qDebug() << "data() is called";

    switch (role) {
    case NameRole:
        return m_items[index.row()].name;
    case EmailRole:
        return m_items[index.row()].email;
    }

    return QVariant(false);
}

// [maps the string property identifiers from views]
QHash<int, QByteArray> ContactsModel::roleNames() const {
    // we defined a hashmap for mapping certain identifiers ("name", "email")
    // that are going to be used inside QML to access data properties
    QHash<int, QByteArray> roles {};
    roles[NameRole] = "name";
    roles[EmailRole] = "email";
    qDebug() << "roleNames() is called (only once)";
    return roles;
}

//
bool ContactsModel::insertRows(int row, int count, const QModelIndex& parent) {
    if (row < 0 || row > rowCount(parent) || count < 0) {
        return false;
    }

    beginInsertRows(parent,
                    row,
                    row + count - 1); // after this call, view knows we started row insertion
    for (int i {row}; i < row + count; i++) {
        m_items.insert(m_items.begin() + i, Contact {});
    }
    endInsertRows(); // after this call, the view is going to be updated to include the new rows
    qDebug() << "end of insertRows(). current row count: " << rowCount(parent);
    qDebug() << "the elements: ";
    const auto c {rowCount(parent)};
    for (int i {0}; i < c; i++) {
        qDebug() << m_items[i].email;
    }
    return true;
}

// a Q_INVOKABLE, accessible through QML code (going to be called to handle insertion, in some internal signal/slot, say button click)
void ContactsModel::appendEmptyRow() {
    insertRows(rowCount(QModelIndex()), 1, QModelIndex());
}

bool ContactsModel::setData(const QModelIndex& index, const QVariant& value, int role) {
    if (!index.isValid()) {
        return false;
    }

    // index contains the (row,column) of which element to update,
    // QVariant 'value' contains the property value of some type (determined by 'role' enumerator)
    Contact& item {m_items[index.row()]};
    switch (role) {
    case NameRole:
        item.name = value.toString();
        break;
    case EmailRole:
        item.email = value.toString();
        break;
    default:
        return false;
    }

    // notifying QML view about the data modification (which rows-cols by doing 'top-left - right-bottom' selection and roles
    emit dataChanged(index, index, {role});

    return true;
}

bool ContactsModel::removeRows(int row, int count, const QModelIndex& parent) {
    if (row < 0 || row > rowCount(parent) || row + count < 0 || row + count > rowCount(parent)) {
        return false;
    }

    // tell the QML view that removal has begun
    beginRemoveRows(parent, row, row + count - 1);

    m_items.erase(m_items.begin() + row, m_items.begin() + row + count);

    // tell the QML view that removal has finished (view will be updated here)
    endRemoveRows();

    return true;
}

// Q_INVOKABLE, accessible through QML code (to handle removal in some internal signal/slot, say button click or mouse area)
void ContactsModel::removeAt(int row) {
    removeRows(row, 1, QModelIndex());
}
