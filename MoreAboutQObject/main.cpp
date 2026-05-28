#include <QCoreApplication>
#include <QDebug>
#include <QObjectList>
#include "ChatRoom.h"
#include "User.h"

// Notice: QObject does not have a copy constructor (it hides it with 'private')
// QObject specifically 'implicitly deletes' the copy constructor, to enforce working with references/pointers only
void printUser(const User* user) {
    qInfo() << "User info: \n\tObject name: "
            << user->objectName() // a function from QPROPERTY (inherited, for all QObjects, for child-parent objects tree organization)
            << "\n\tUsername: " << user->username() // a custom getter
            << "\n\tParent:" << user->parent()->objectName();

    // print the children of User QObject
    const QObjectList& cn {user->children()};
    for (int i {0}; i < cn.length(); i++) {
        qInfo() << "\tChild #" << (i + 1) << ": " << cn[i]->objectName();
    }
}

int main(int argc, char* argv[]) {
    QCoreApplication a(argc, argv);

    User user1 {"user_1", &a};
    User* user2 {new User("user_2", &a)};
    User* user3 {new User("user_3", user2)};

    // (if printUser() accepted User by value, but there's no accessible copy constructor!):
    // printUser(user1);
    // printUser(*user2);
    // printUser(*user3);
    // printUser(&user1);
    // printUser(user2);
    // printUser(user3);

    ChatRoom room {};
    room.addUser("Ivan");
    room.addUser("Bunny");
    room.addUser("Voicee");

    return QCoreApplication::exec();
}
