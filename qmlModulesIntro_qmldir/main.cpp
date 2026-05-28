#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // needed to work with QML Modules to avoid qml warnings about import path and problems with finding module
    // (remember the 'installed module' warning before, when I first staretd Qt, this fixes it)
    // making use of module identifier, to not enter absolute path to module everytime in QML
    // (similar to how includeDirectories work for C++ headers?)
    engine.addImportPath("qrc:/qt/qml/qmlModulesIntro_qmldir/");

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("qmlModulesIntro_qmldir", "Main");

    return QCoreApplication::exec();
}
