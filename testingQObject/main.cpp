#include <QCoreApplication>
#include <QDebug>
#include <QObject>
#include <QString>
// #include "Task.h"
#include "TaskManager.h"

// basically, a 'slot' function that should be called whenever 'signal' taskCompleted() is emitted (for now -- just a function)
// void onTaskCompleted(const QString& description) {
//     qInfo() << "[taskCompleted slot from main.cpp]: " << description;
// }

int main(int argc, char* argv[]) {
    QCoreApplication a(argc, argv);
    // Task* task1 {new Task("build todo app!", &a)};
    // Task* task2 {new Task("build ui", &a)};

    // // Some QtCore meta-object code in order to connect signal from 'Task' to slot 'onTaskCompleted'
    // QObject::connect(task1, &Task::taskCompleted, onTaskCompleted);
    // QObject::connect(task2, &Task::taskCompleted, onTaskCompleted);

    // task1->complete(); // the 'complete()' is called, emits taskCompleted() ---> all slots (here: onTaskCompleted()) are called
    // task2->complete();

    TaskManager* tm {new TaskManager(&a)};
    tm->addTask(new Task("build app"));
    tm->addTask(new Task("build ui"));
    tm->addTask(new Task("fix clang styling"));

    tm->completeAllTasks();

    return QCoreApplication::exec();
}
