#include "ChatRoom.h"
#include <QDebug>

ChatRoom::ChatRoom(QObject* parent)
    : QObject {parent} {
}

void ChatRoom::addUser(const QString& username) {
    // checks for existing username...
    User* newUser {new User(username, this)};
    connect(newUser, &User::messageSent, this, &ChatRoom::onMessageReceived);
    m_users.append(newUser);
    qInfo() << username << "has joined the chat\n";
}

void ChatRoom::removeUser(const QString& username) {
    for (User* u : m_users) {
        if (u->username() == username) {
            qInfo() << username << "has left the chat\n";
            m_users.removeOne(u);
            delete u;
            return;
        }
    }
    qInfo() << username << "is not found\n";
}

ChatRoom::~ChatRoom() {
    qDeleteAll(m_users); // 'delete' operator is used on each element of container
    m_users.clear();     // get rid of dangling pointers? But why, if ChatRoom is anyway destroyed?
}
