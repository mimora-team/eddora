import QtQuick
import QtQuick.Layouts

// Single action row used in the title-bar menu.
Rectangle {
    id: root
    property string icon: ""
    property string title: ""
    property string subtitle: ""
    property string shortcut: ""
    property bool danger: false
    property bool submenu: false
    property bool submenuOpen: false
    signal clicked()
    signal hovered()

    implicitHeight: subtitle.length > 0 ? 50 : 36
    width: parent ? parent.width : 280
    height: implicitHeight
    radius: 8
    color: mouse.containsMouse || (root.submenu && root.submenuOpen) ? Theme.hover : "transparent"
    Behavior on color { ColorAnimation { duration: 90 } }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 10
        anchors.rightMargin: 10
        spacing: 10

        Icon {
            Layout.alignment: Qt.AlignVCenter
            visible: root.icon.length > 0
            name: root.icon
            size: 16
            color: root.danger ? Theme.danger : Theme.textSecondary
        }

        Column {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            spacing: 1

            Text {
                width: parent.width
                text: root.title
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignLeft
                LayoutMirroring.enabled: false
                font.family: Theme.proseFont
                font.pixelSize: 13
                font.weight: Font.Medium
                color: root.danger ? Theme.danger : Theme.text
            }

            Text {
                visible: root.subtitle.length > 0
                width: parent.width
                text: root.subtitle
                elide: Text.ElideMiddle
                horizontalAlignment: Text.AlignLeft
                LayoutMirroring.enabled: false
                font.family: Theme.proseFont
                font.pixelSize: 11
                color: Theme.textMuted
            }
        }

        Text {
            Layout.alignment: Qt.AlignVCenter
            visible: root.shortcut.length > 0
            text: root.shortcut
            font.family: Theme.proseFont
            font.pixelSize: 11
            color: Theme.textMuted
        }

        Icon {
            Layout.alignment: Qt.AlignVCenter
            visible: root.submenu
            name: "chevron-down"
            size: 13
            rotation: -90
            color: root.submenuOpen ? Theme.accent : Theme.textMuted
        }
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onEntered: root.hovered()
        onClicked: root.clicked()
    }
}
