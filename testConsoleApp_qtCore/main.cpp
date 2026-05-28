#include <QCoreApplication>
#include <QTextStream> // analogous to I/O from <iostream> (lower-level, from QtCore)
#include <QString>     // analogous to <string>
#include <QDebug>
#include <QTimer>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // Set up code that uses the Qt event loop here.
    // Call QCoreApplication::quit() or QCoreApplication::exit() to quit the application.
    // A not very useful example would be including
    // #include <QTimer>
    // near the top of the file and calling
    // QTimer::singleShot(5000, &a, &QCoreApplication::quit);
    // which quits the application after 5 seconds.
    QTimer::singleShot(5000, &a, &QCoreApplication::quit);


    // QTextStream input(stdin);   // FILE* passed through 'stdin' macro (standard input FILE*), not std::cin!
    // QTextStream output(stdout); // FILE* passed through 'stdout' macro (standard output FILE*), not std::cout!

    // output << "Enter your username: ";
    // output.flush();

    // QString username = input.readLine();
    // output << "Hello, " << username;
    // output.flush();

    QTextStream input(stdin);   // FILE* passed through 'stdin' macro (standard input FILE*), not std::cin!
    qInfo() << "Enter your username: ";
    QString username = input.readLine();
    qInfo() << "Hello, " << username;

    // If you do not need a running Qt event loop, remove the call
    // to QCoreApplication::exec() or use the Non-Qt Plain C++ Application template.
    return QCoreApplication::exec();
}
