import QtQuick

// Text button with a few visual variants used in dialogs and menus.
Rectangle {
    id: root
    property string label: ""
    property string icon: ""
    property string variant: "secondary" // primary | secondary | ghost | danger
    signal clicked()

    readonly property color labelColor: variant === "primary" ? Theme.onAccent
                                       : variant === "danger" ? Theme.danger
                                       : Theme.text

    implicitWidth: buttonRow.implicitWidth + 28
    implicitHeight: 34
    width: implicitWidth
    height: implicitHeight
    radius: 9
    scale: mouse.pressed ? 0.97 : 1.0
    color: {
        if (variant === "primary")
            return mouse.containsMouse ? Theme.accentHover : Theme.accent;
        if (variant === "danger")
            return mouse.containsMouse ? Theme.alpha(Theme.danger, 0.22) : Theme.dangerSoft;
        if (variant === "ghost")
            return mouse.containsMouse ? Theme.hover : "transparent";
        return mouse.containsMouse ? Theme.hover : Theme.surfaceAlt;
    }
    border.width: variant === "secondary" ? 1 : 0
    border.color: Theme.border
    opacity: enabled ? 1.0 : 0.45
    Behavior on scale { NumberAnimation { duration: 80 } }
    Behavior on color { ColorAnimation { duration: 110 } }

    Row {
        id: buttonRow
        anchors.centerIn: parent
        spacing: 7

        Icon {
            anchors.verticalCenter: parent.verticalCenter
            visible: root.icon.length > 0
            name: root.icon
            size: 15
            color: root.labelColor
        }

        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: root.label
            font.family: Theme.proseFont
            font.pixelSize: 13
            font.weight: Font.DemiBold
            color: root.labelColor
        }
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        enabled: root.enabled
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
