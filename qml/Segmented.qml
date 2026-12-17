import QtQuick
import QtQuick.Controls

// Segmented control used for view mode selection.
Rectangle {
    id: root
    property var options: []
    property string currentValue: ""
    property real itemHeight: 30
    property bool compact: false
    signal selected(string value)

    implicitWidth: row.implicitWidth + 6
    implicitHeight: itemHeight + 6
    width: implicitWidth
    height: implicitHeight
    radius: 10
    color: Theme.surfaceAlt
    border.width: 1
    border.color: Theme.border

    Row {
        id: row
        anchors.centerIn: parent
        spacing: 2

        Repeater {
            model: root.options
            delegate: Rectangle {
                id: segment
                required property var modelData
                readonly property bool selected: root.currentValue === modelData.value

                width: segmentRow.implicitWidth + (root.compact ? 20 : 24)
                height: root.itemHeight
                radius: 7
                color: selected ? Theme.segmentSelected
                                : (mouse.containsMouse ? Theme.hover : "transparent")
                border.width: selected ? 1 : 0
                border.color: Theme.border
                Behavior on color { ColorAnimation { duration: 110 } }

                Row {
                    id: segmentRow
                    anchors.centerIn: parent
                    spacing: 5
                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        visible: segment.modelData.icon !== undefined && segment.modelData.icon !== ""
                        name: visible ? segment.modelData.icon : ""
                        size: 15
                        color: segment.selected ? Theme.accent : Theme.textSecondary
                    }
                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        visible: (segment.modelData.label || "").length > 0
                        text: segment.modelData.label || ""
                        font.family: Theme.proseFont
                        font.pixelSize: root.compact ? 12 : 13
                        font.weight: segment.selected ? Font.DemiBold : Font.Medium
                        color: segment.selected ? Theme.text : Theme.textSecondary
                    }
                }

                MouseArea {
                    id: mouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.selected(segment.modelData.value)
                }

                AppToolTip {
                    anchorItem: segment
                    hovered: mouse.containsMouse
                    text: segment.modelData.tooltip || ""
                    delay: 550
                }
            }
        }
    }
}
