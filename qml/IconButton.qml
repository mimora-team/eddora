import QtQuick
import QtQuick.Controls

// Compact icon button used throughout the header, toolbar and panels.
Item {
    id: root
    property string icon: ""
    property string label: ""
    property string tooltip: ""
    property bool active: false
    property bool showActive: true
    property color iconColor: Theme.textSecondary
    property color activeColor: Theme.accent
    property color hoverColor: Theme.hover
    property color activeBg: Theme.accentSoft
    property real buttonSize: 34
    property real iconSize: 18
    property real radius: 9
    property real horizontalPadding: label.length > 0 ? 11 : 0
    signal clicked()

    implicitWidth: label.length > 0 ? content.implicitWidth + horizontalPadding * 2 : buttonSize
    implicitHeight: buttonSize
    opacity: enabled ? 1.0 : 0.36

    Rectangle {
        anchors.fill: parent
        radius: root.radius
        color: root.active && root.showActive ? root.activeBg
                                                 : (mouse.containsMouse ? root.hoverColor : "transparent")
        border.width: root.active && root.showActive ? 1 : 0
        border.color: Theme.accentBorder
        Behavior on color { ColorAnimation { duration: 110 } }
    }

    Item {
        id: content
        anchors.centerIn: parent
        implicitWidth: row.implicitWidth
        implicitHeight: row.implicitHeight

        Row {
            id: row
            spacing: 6
            Icon {
                anchors.verticalCenter: parent.verticalCenter
                name: root.icon
                size: root.iconSize
                color: root.active && root.showActive ? root.activeColor : root.iconColor
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                visible: root.label.length > 0
                text: root.label
                font.family: Theme.proseFont
                font.pixelSize: 12
                font.weight: Font.DemiBold
                color: root.active && root.showActive ? root.activeColor : root.iconColor
            }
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

    ToolTip {
        id: tip
        visible: mouse.containsMouse && root.tooltip.length > 0
        delay: 500
        text: root.tooltip
        font.family: Theme.proseFont
        font.pixelSize: 12
        padding: 0
        background: Rectangle {
            color: Theme.tooltipBg
            radius: 7
            implicitWidth: tipLabel.implicitWidth + 20
            implicitHeight: tipLabel.implicitHeight + 12
        }
        contentItem: Text {
            id: tipLabel
            text: tip.text
            color: Theme.tooltipText
            font: tip.font
        }
    }
}
