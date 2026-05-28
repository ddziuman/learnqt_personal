// needed to make pure-QML instance (no C++) a Singleton, accessible without instantiating multiple such objects in QML
pragma Singleton
import QtQuick

// default 'Item' QML object type is for something 'basic' thatneeds to be VISUAL, displayed,
// while QtObject is a non-visual basic QML object type, specifically for creating such re-usable singletons with properties
QtObject { // (similar to QObject from C++, but for QML types)
    property bool isDarkTheme: true // editable 'theme' property ('property' is what others will use, pure 'property' is one-directonal property binding)
    readonly property color primaryColor: isDarkTheme ? "#5c85ff" : "#003cee"
    readonly property color secondaryColor: "#da9603"
    readonly property color backgroundColor: isDarkTheme ? "#121212" : "#FFFFFF"
    readonly property color errorColor: isDarkTheme ? "#cc3737" : "#d6042a"
    readonly property color textColor: isDarkTheme ? "#FFFFFF" : "#000000"
}

// example of usage: Styles.backgroundColor, Styles.errorColor, etc.
