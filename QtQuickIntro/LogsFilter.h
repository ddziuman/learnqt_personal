#ifndef LOGSFILTER_H
#define LOGSFILTER_H

#include <QObject>
#include <QString>

// [needed for Singleton exposure, specifically registering the TYPE, imperatively, via 'qmlRegisterSingletonType()', or no-default-constructor static creation]
// #include <QQmlEngine>

// [needed for Singleton exposure, done through the macro-only way (no extra modules, or main code bothering, everything in class)]
#include <QtQml/qqmlregistration.h>

class LogsFilter : public QObject {
    Q_OBJECT // for representation of instances in tree structure of the app, QML integration, and automatic signals/slots setup

    // [needed for Singleton exposure, done through the macro-only way (no extra modules, or main code bothering, everything in class)]\
    // will register the class Singleton by the same name in QML module file belongs to

    // QML_SINGLETON // [basic funtionality of creating only one object, no static functions needed IF WE HAVE DEFAULT CONSTRUCTOR / default arguments
    // (only needed for Singleton instantiable QML object types!)
    // (without singleton, in variant c), we need to explicitly instantiate objects in QML)

    QML_ELEMENT // [registers the class as "instantiable QML object type", (but Singleton?), no main code modifications needed]
    // QML_NAMED_ELEMENT(SomeOtherNameLogger) [used to expose the class instance only by this name, not identical-to-type name]

    // Q_PROPERTY macro gives us auto-signal notifications (it means when we emit the given NOTIFY signal,
    // the Q_PROPERTY will automatically update QML). It also gives meta-object support and provides a conventional way of registering properties
    // from C++ QObjects to QML elements

    // to grant QML ability to read/write propertiess of this C++ QObject,
    // such as "source: obj.filePath" (getter called automatically)
    // or "obj.filePath = "123.txt"" (setter called automatically)

    // meta-object system parsed by MOC (meta-object compiler from Qt) allows automatic binding of these methods and signals to the meta properties
    Q_PROPERTY(QString filePath READ filepath WRITE setFilePath NOTIFY filePathChanged)
    Q_PROPERTY(QString filteredLogs READ filteredLogs NOTIFY filteredLogsChanged)
    Q_PROPERTY(QString fileName READ getFileName NOTIFY fileNameChanged)
public:
    // explicit LogsFilter(QObject* parent = nullptr); // Suppose we don't have this constructor with default arguments
    LogsFilter(/*const QString& path,*/ QObject* parent = nullptr);

    // getters (READ)
    const QString& filepath() const;
    const QString& filteredLogs() const;
    QString getFileName() const; // getter for filename (also used in Q_PROPERTY!)

    // setters (WRITE)
    void setFilePath(const QString& newPath);

    // Q_INVOKABLEs (non-property functions that are needed to be called in QML, Q_INVOKABLE makes them 'available' for QML)
    Q_INVOKABLE void searchLogs(const QString& type); // search logs by type (type is provided from QML

    // [needed for Singleton exposure, specifically registering the TYPE, imperatively, via 'qmlRegisterSingletonType()']
    // this function has to ensure that instance is going to be SINGLE in the program
    // also, it can be used with macro-based Singleton with little modification (no need for s_instance anymore)
    // static inline LogsFilter* s_instance {nullptr};
    // static LogsFilter* instance(QQmlEngine*, QJSEngine*);

    // [needed for macro-based Singleton instantiation in QML engine, when we DON'T HAVE DEFAULT CONSTRUCTOR or full default args]
    // (a static function returning a new instance of object, it could've been any name)
    // static LogsFilter* create(QQmlEngine*, QJSEngine*);

signals:
    // signals (NOTIFY)
    void filePathChanged(); // emitted by 'setFilePath'
    void filteredLogsChanged();
    void fileNameChanged(); // emitted by 'setFilePath'

private:
    // filepath
    // filename - derived from the filepath (so just a public getter)
    // filter logs
    QString m_filteredLogs {""}; // (could also be QStringList)
    QString m_filePath {""};
};

#endif // LOGSFILTER_H
