#ifndef CONTACTSMODEL_H
#define CONTACTSMODEL_H

#include <QAbstractListModel> // a specialized class derived from QAbstractItemModel, for simple 1-dimensional list of data rows
#include <QString>
#include <qqmlintegration.h>
#include <vector> // STL containers is the actual recommended way of owning data within data models
// (QT provided containers are 'legacy', because they do not support MOVE SEMANTICS)

class ContactsModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

public:
    explicit ContactsModel(QObject* parent = nullptr);

    enum {
        NameRole = Qt::UserRole,
        EmailRole
    }; // needed to provide string identifiers for QML to access data props by indexed 'roles' mapped to item properties in ::data()

    struct Contact {
        QString name {};
        QString email {};
    };

    // [from QAbstractItemModel, going to be used by views to get data from model)
    virtual int rowCount(const QModelIndex& parent) const override;
    virtual QVariant data(const QModelIndex& index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;

    // [from QAbstractItemModel, used to insert new data into the data model]
    virtual bool insertRows(int row, int count, const QModelIndex& parent) override;
    // (will be called by us from QML as handler for inserting new empty row)
    Q_INVOKABLE void appendEmptyRow();

    // [from QAbstractItemModel, called when the bound properties from model are changed through the view]
    virtual bool setData(const QModelIndex& index, const QVariant& value, int role) override;

    // [from QAbstractItemModel, used to remove existing rows from the data model]
    virtual bool removeRows(int row, int count, const QModelIndex& parent) override;
    // (will be called by us from QML as handler for removing row -- and call 'removeRows' inside)
    Q_INVOKABLE void removeAt(int row);

private:
    std::vector<Contact> m_items {};
};

#endif // CONTACTSMODEL_H
