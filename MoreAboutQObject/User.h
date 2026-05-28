#ifndef USER_H
#define USER_H

#include <QObject>
#include <QString>

class User : public QObject {
    Q_OBJECT
public:
    explicit User(const QString& username, QObject* parent = nullptr);
    const QString& username() const;

public slots:
    void sendMessage(const QString& message); // ???

private:
    QString m_username {};

signals:
    // user can send messages to others (so we have to NOTIFY them)
    void messageSent(const QString& senderUsername, const QString& message);
};

#endif // USER_H
