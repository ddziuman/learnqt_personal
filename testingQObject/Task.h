#ifndef TASK_H
#define TASK_H

#include <QObject>
#include <QString>

class Task : public QObject
{
    Q_OBJECT
public:
    explicit Task(QString description, QObject* parent = nullptr);

    const QString& description();
    bool completed();

    void complete();

private:
    QString m_description{};
    bool m_completed {};

    // (accessible because of qt internal compiler extension, can be used because of Q_OBJECT macro
signals:
    void taskCompleted(const QString& description); // (signal function doesn't need to be implemented)
};

#endif // TASK_H
