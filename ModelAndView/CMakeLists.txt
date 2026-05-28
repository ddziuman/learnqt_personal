cmake_minimum_required(VERSION 3.16)

project(ModelAndView VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appModelAndView
    main.cpp
)

qt_add_qml_module(appModelAndView
    URI ModelAndView
    VERSION 1.0 # don't forget this version! it is very important to work with importing QML Modules
    QML_FILES
        Main.qml
	QML_FILES ListExample.qml
	QML_FILES CustomDataset.qml
	QML_FILES GridExample.qml
	SOURCES ContactsModel.h ContactsModel.cpp
	SOURCES
	QML_FILES EditableText.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appModelAndView PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appModelAndView
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appModelAndView
    PRIVATE Qt6::Quick
)

install(TARGETS appModelAndView
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
