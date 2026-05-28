cmake_minimum_required(VERSION 3.16)

project(QtResourceSystemIntro VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# (use this only when prefer using .qrc files, instead of raw resource files, or using both)
# (also note, that .qrc is built into executable, while files are not? Also, .qrc allows logical-only structuring and aliasing resources, and define locals)
set(CMAKE_AUTORCC ON) # needed for QtResourceSystem RCC compiler to bundle resources automatically?

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appQtResourceSystemIntro
    main.cpp
)

qt_add_qml_module(appQtResourceSystemIntro
    URI QtResourceSystemIntro
    QML_FILES
        Main.qml
    RESOURCES
        resources.qrc # we may prefer using QCC resource compiler or just putting there plain resources without .qrc
	QML_FILES ProfileLink.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appQtResourceSystemIntro PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appQtResourceSystemIntro
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appQtResourceSystemIntro
    PRIVATE Qt6::Quick
)

install(TARGETS appQtResourceSystemIntro
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
