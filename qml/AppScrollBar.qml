import QtQuick
import QtQuick.Controls

// Slim, theme-aware scroll bar.
ScrollBar {
    id: root
    property color barColor: Theme.scrollbar
    property color activeColor: Theme.accent
    padding: 2

    contentItem: Rectangle {
        implicitWidth: 6
        implicitHeight: 6
        radius: 3
        color: root.pressed || root.hovered ? root.activeColor : root.barColor
        opacity: root.active ? 1.0 : 0.0
        Behavior on opacity { NumberAnimation { duration: 180 } }
        Behavior on color { ColorAnimation { duration: 120 } }
    }

    background: Item {}
}
