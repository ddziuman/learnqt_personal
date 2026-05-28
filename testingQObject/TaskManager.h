#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <QList>
#include <QObject>
#include "Task.h"

class TaskManager : public QObject {
    Q_OBJECT

public:
    explicit TaskManager(QObject *parent = nullptr);

    void addTask(Task* task);
    void completeAllTasks();

public slots:
    void onTaskCompleted(const QString& description);

private:
    QList<Task*> m_tasks {};
};

#endif // TASKMANAGER_H
