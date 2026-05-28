import QtQuick
import StyleModule 1.0

// QML-element-inheritance is done like this: just make the base element ROOT of the derived element, like this:
CustomButton {
    bgColor: Styles.errorColor
    textColor: Styles.textColor
}
