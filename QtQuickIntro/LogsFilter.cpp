#include "LogsFilter.h"
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QIODevice>
#include <QLatin1StringView>
#include <QString>
#include <QStringView>
#include <QTextStream>
#include <QUrl>

// notice: we previously explicitly defined a non-default constructor, in order to demonstate
// the potential need of having a static create function, even with the macro-way of creating Singleton
LogsFilter::LogsFilter(/*const QString& path,*/ QObject* parent)
    : QObject {parent}
    , m_filePath {"" /*path*/} {
}

// getters (READ)
const QString& LogsFilter::filepath() const {
    return m_filePath;
}

const QString& LogsFilter::filteredLogs() const {
    return m_filteredLogs;
}

QString LogsFilter::getFileName() const {
    if (m_filePath.isEmpty()) {
        return QLatin1StringView {"No file chosen."};
    }
    QFileInfo fileInfo {
        m_filePath}; // OS-independent API to retrieve file information (not opening it) [basically used for convenient os+file-string api]
    if (!fileInfo.exists()) {
        return QLatin1StringView {"File does not exist."};
    }
    return fileInfo.fileName();
}

// setters (WRITE)
void LogsFilter::setFilePath(const QString& newPath) {
    QString localPath {QUrl(newPath).toLocalFile()}; // removes the 'file:///' URL part
    // should I somehow handle setting the wrong file format?
    // constraint the possible file extensions?
    if (m_filePath != newPath) {
        m_filePath = localPath;
        emit filePathChanged(); // change signal is handled by QML because of Q_PROPERTY binding
        emit fileNameChanged(); // change signal is handled by QML, because of Q_PROPERTY binding
    }
}

// invokables (QML non-property function integration)
void LogsFilter::searchLogs(const QString& type) {
    if (m_filePath.isEmpty())
        return;
    QFile file {
        m_filePath}; // OS-agnostic work with files in order to read/write it (text, binaries, resources, etc).
                     // Can be used by itself, or in conjunction with QTextStream or QDataStream
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    m_filteredLogs.clear();
    m_filteredLogs.reserve(100);

    QTextStream in(&file); // text IO stream in order to read/write to some OPENED file descriptor
    while (!in.atEnd()) {
        QStringView line {in.readLine()};
        if (line.startsWith(type)) {
            QStringView log {line.sliced(type.size() + 2)}; // 2 is ': ' after the type
            m_filteredLogs.append(log).append('\n'); // could've also used here the QStringList
            qDebug() << m_filteredLogs;
        } // we have a contract that file has to be of certain format INFO: , WARNING: , etc.
    }
    emit filteredLogsChanged();
}

// LogsFilter* LogsFilter::create(QQmlEngine*, QJSEngine*) {
//     return new LogsFilter("");
// }

// LogsFilter* LogsFilter::instance(QQmlEngine*, QJSEngine*) {
//     if (!s_instance) {
//         s_instance = new LogsFilter();
//     }
//     return s_instance;
// }
