#include "User.h"

User::User(const QString& username, QObject* parent)
    : QObject {parent}
    , m_username {username} {
    setObjectName(username);
}

const QString& User::username() const {
    return m_username;
}

// why does my SLOT emits SIGNAL?
void User::sendMessage(const QString& message) {
    emit messageSent(m_username, message);
}
