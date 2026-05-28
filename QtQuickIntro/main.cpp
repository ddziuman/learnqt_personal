#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QScopedPointer>
// #include "LogsFilter.h"

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);

    // QScopedPointer is basically qt version of 'std::unique_ptr'
    // QScopedPointer<LogsFilter> logsFilter {new LogsFilter {}};

    // QQmlApplicationEngine:
    // - used to load and manage QML components in the GUI app
    // - also can be used for C++ code integration with QML
    QQmlApplicationEngine engine;

    // a) [context properties way of integration - not recommended]
    // root QQmlContext is owner of all QML-document objects with 'id'
    // data we provide to root context is available ANYWHERE in QML, without any imports
    // [behaviour kinda like global variables]
    // engine.rootContext()->setContextProperty("MyMessage", "Hello");
    // // now we can interact with 'logsFilter' object through QML by 'logsFilter' identifier
    // // all Q_PROPERTYs, Q_INVOKABLEs are now accessible through the common identifier 'logsFilter.<member>'
    // engine.rootContext()->setContextProperty("logsFilter", logsFilter.get());

    // b) [exposing Singletons] (imperative way using 'qmlRegisterSingletonType' / 'qmlRegisterSingletonInstance', tooling unfriendly)
    // - requires explicit importing in QML (import QtCustomLogsFilter <versions>)
    // - 4th argument is type name, used within QML to refer to the C++ object ("LogsFilter")
    // qmlRegisterSingletonInstance("QtCustomLogsFilter", 1, 0, "LogsFilter", logsFilter.get());
    // qmlRegisterSingletonType<LogsFilter>("QtCustomLogsFilter",
    //                                      1,
    //                                      0,
    //                                      "LogsFilter",
    //                                      LogsFilter::instance);
    // (notice that we are not creating the instance, we are passing the callback!

    // c) [exposing Singletons] (macro way [Qt 6+], "instantiable QML type object" via Q_ELEMENT and singleton policy via Q_SINGLETON macros)
    //  [no code is needed here in main, he-he!]
    //  in order to use the macro-exposed Singletons, we have to import the <URI-resource-qml-module> in QML, containing the class.
    //  (the URI is known in CMakeLists.txt, basically the module our file is part of)

    // (signal/slot connection, using QObject API)
    QObject::connect(
        &engine, // signal sender
        // signal (emitted if engine fails to create root QML component
        &QQmlApplicationEngine::objectCreationFailed,
        &app,                                 // slot owner
        []() { QCoreApplication::exit(-1); }, // slot (fallback handler on early failure)
        Qt::QueuedConnection);                // for multi-threaded apps, for thread safety?

    // loads registered QML root via URI (QML_FILES in CMakeLists "Main" from URI "QtQuickIntro"
    // all defined in 'qt_add_qml_module()' from CMakeLists.txt)
    // This QML element becomes the main application UI root element

    engine.loadFromModule("QtQuickIntro", "Main");

    return QCoreApplication::exec();
}
