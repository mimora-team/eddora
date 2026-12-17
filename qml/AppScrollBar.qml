import QtQuick
import QtQuick.Controls

// Slim, theme-aware scroll bar.
ScrollBar {
    id: root
    padding: 2

    contentItem: Rectangle {
        implicitWidth: 6
        implicitHeight: 6
        radius: 3
        color: root.pressed || root.hovered ? Theme.accent : Theme.scrollbar
        opacity: root.active ? 1.0 : 0.0
        Behavior on opacity { NumberAnimation { duration: 180 } }
        Behavior on color { ColorAnimation { duration: 120 } }
    }

    background: Item {}
}
