#ifndef NOTESMODEL_H
#define NOTESMODEL_H

#include <QAbstractListModel>
#include <QDateTime>
#include <QVariantMap>
#include <QVector>
#include <qqmlintegration.h>

class NotesModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(int count READ count NOTIFY countChanged FINAL)

public:
    explicit NotesModel(QObject* parent = nullptr);
    enum Roles { TitleRole = Qt::UserRole + 1, ContentRole, TimestampRole };
    Q_ENUM(Roles)
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role) override;
    QHash<int, QByteArray> roleNames() const override;
    // add insertRows and removeRows!

    int count() const;

    Q_INVOKABLE void addNote(const QString& title);
    Q_INVOKABLE void removeNote(int index);
    Q_INVOKABLE void updateNote(int index, const QString& newContent);
    Q_INVOKABLE void updateTitle(int index, const QString& newTitle);
    Q_INVOKABLE QVariantMap get(int index) const; // REMOVED THIS ONE!!!

signals:
    void countChanged();

private:
    struct Note {
        QString title;
        QString content;
        QDateTime timestamp;
    };

    QVector<Note> m_notes;
    bool isValidRow(int row) const;
    void touch(Note& note);
};

#endif // NOTESMODEL_H
