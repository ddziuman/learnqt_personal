#ifndef CHATROOM_H
#define CHATROOM_H

#include <QList>
#include <QObject>
#include <QString>
#include "User.h"

class ChatRoom : public QObject {
    Q_OBJECT
public:
    explicit ChatRoom(QObject* parent = nullptr);

    // chat room has ability to add users
    void addUser(const QString& username);

    // chat room has ability to remove users
    void removeUser(const QString& username);

    // destructor is needed, to clear non-smart pointers from QList m_users upon ChatRoom destruction
    ~ChatRoom();

private slots:
    // chat room has to process messages coming from some User member
    void onMessageReceived(const QString& senderUsername, const QString& message);

private:
    QList<User*> m_users {};
};

#endif // CHATROOM_H
