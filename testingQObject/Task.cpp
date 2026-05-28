#include "Task.h"
#include <QDebug>
#include <QString>

Task::Task(QString description, QObject* parent)
    : QObject{parent}
    , m_description{description}
    , m_completed{false} {}

const QString& Task::description() {
    return m_description;
}

void Task::complete() {
    if (!m_completed) {
        m_completed = true;
        qInfo() << "task completed. Description: " << m_description;

        // When this SIGNAL is emitted, every SLOT that IS connected to this SIGNAL, is called (in what order? - for this class doesn't matter)
        emit taskCompleted(m_description);
    }
}
