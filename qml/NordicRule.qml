import QtQuick

// Rune-inspired gold divider that sits beneath H1 headings: two quiet rules
// flanking a small gold diamond, as on the Eddora branding board.
Item {
    id: root
    property color lineColor: Theme.previewBorderStrong
    property color accentColor: Theme.previewGold

    implicitWidth: 96
    implicitHeight: 10
    width: implicitWidth
    height: implicitHeight

    Rectangle {
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        width: 34
        height: 1
        color: root.lineColor
    }

    Rectangle {
        anchors.centerIn: parent
        width: 8
        height: 8
        rotation: 45
        radius: 1
        antialiasing: true
        color: root.accentColor

        Rectangle {
            anchors.centerIn: parent
            width: 2.4
            height: 2.4
            antialiasing: true
            color: Theme.previewBg
        }
    }

    Rectangle {
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        width: 34
        height: 1
        color: root.lineColor
    }
}
