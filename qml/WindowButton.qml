import QtQuick

// Custom caption button for the frameless window.
Item {
    id: root
    property string icon: ""
    property bool danger: false
    signal clicked()

    implicitWidth: 44
    implicitHeight: 46

    Rectangle {
        anchors.fill: parent
        color: mouse.containsMouse ? (root.danger ? "#E5484D" : Theme.hover) : "transparent"
        Behavior on color { ColorAnimation { duration: 100 } }
    }

    Icon {
        anchors.centerIn: parent
        name: root.icon
        size: 15
        color: mouse.containsMouse && root.danger ? "#FFFFFF" : Theme.textSecondary
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        onClicked: root.clicked()
    }
}
