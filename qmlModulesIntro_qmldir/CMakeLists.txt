cmake_minimum_required(VERSION 3.16)

project(qmlModulesIntro_qmldir VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appqmlModulesIntro_qmldir
    main.cpp
)

qt_add_qml_module(appqmlModulesIntro_qmldir
    URI qmlModulesIntro_qmldir
    VERSION 1.0 # always specify version, when working with QML Modules! otherwise bad things happen
    QML_FILES
        Main.qml
RESOURCES Components/ButtonsModule/qmldir StyleModule/qmldir
QML_FILES Components/ButtonsModule/CustomButton.qml Components/ButtonsModule/DangerButton.qml Components/ButtonsModule/PrimaryButton.qml Components/ButtonsModule/SecondaryButton.qml StyleModule/Styles.qml
)

# (might be needed for the QtCreator tooling to hide warnings about import paths of the modules, although project is already builds and runs)
# (in my case: it seems it's not needed? in my case they 'break' the module system, instead of fixing it?)
# list(APPEND QML_DIRS ${CMAKE_SOURCE_DIR})   # a list variable, with one cmake source dir element (root directory)
# set(QML_IMPORT_PATH "${QML_DIRS}" CACHE STRING "Qt Creator-specific extra qml import path") # variable QtCreator needs to

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appqmlModulesIntro_qmldir PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appqmlModulesIntro_qmldir
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appqmlModulesIntro_qmldir
    PRIVATE Qt6::Quick
)

install(TARGETS appqmlModulesIntro_qmldir
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
