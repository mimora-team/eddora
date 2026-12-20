import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    implicitHeight: 42

    signal tabSelected(int index)
    signal tabCloseRequested(int index)
    signal newTabRequested()

    function ensureVisible() {
        if (!tabFlick)
            return;
        const item = tabRepeater.itemAt(Doc.currentTab);
        if (!item)
            return;
        const left = item.x;
        const right = item.x + item.width;
        let target = tabFlick.contentX;
        if (left < tabFlick.contentX)
            target = left;
        else if (right > tabFlick.contentX + tabFlick.width)
            target = right - tabFlick.width;
        const maxX = Math.max(0, tabFlick.contentWidth - tabFlick.width);
        tabFlick.contentX = Math.max(0, Math.min(maxX, target));
    }

    onVisibleChanged: {
        if (visible)
            Qt.callLater(ensureVisible);
    }

    Connections {
        target: Doc
        function onCurrentTabChanged() { Qt.callLater(root.ensureVisible); }
        function onTabsChanged() { Qt.callLater(root.ensureVisible); }
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: 4
        anchors.rightMargin: 4
        height: 1
        color: Theme.border
        opacity: 0.7
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 4
        anchors.rightMargin: 4
        spacing: 4

        Flickable {
            id: tabFlick
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.topMargin: 5
            Layout.bottomMargin: 6
            clip: true
            contentWidth: tabRow.width
            contentHeight: height
            boundsBehavior: Flickable.StopAtBounds
            flickableDirection: Flickable.HorizontalFlick
            interactive: contentWidth > width

            ScrollBar.horizontal: AppScrollBar {
                policy: tabFlick.contentWidth > tabFlick.width + 1 ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
                barColor: Theme.scrollbar
                activeColor: Theme.accent
            }

            Row {
                id: tabRow
                height: tabFlick.height
                spacing: 4

                Repeater {
                    id: tabRepeater
                    model: Doc.tabs

                    delegate: Rectangle {
                        id: tabItem
                        required property var modelData
                        required property int index

                        readonly property bool activeTab: index === Doc.currentTab
                        readonly property bool tabDirty: modelData && modelData.dirty === true
                        readonly property string tabTitle: modelData && modelData.fileName
                                                                    ? modelData.fileName : "Untitled.md"

                        TextMetrics {
                            id: tabMetrics
                            font.family: Theme.proseFont
                            font.pixelSize: 12
                            font.weight: Font.DemiBold
                            text: tabItem.tabTitle
                        }

                        width: Math.min(232, Math.max(136, Math.ceil(tabMetrics.advanceWidth) + 82))
                        height: tabFlick.height
                        radius: 8
                        color: activeTab ? Theme.surface
                                         : (tabMouse.containsMouse ? Theme.hover : "transparent")
                        border.width: activeTab ? 1 : 0
                        border.color: activeTab ? Theme.border : "transparent"

                        Rectangle {
                            visible: tabItem.activeTab
                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: 3
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: Math.max(18, parent.width - 22)
                            height: 2
                            radius: 1
                            color: Theme.accent
                            opacity: 0.9
                        }

                        MouseArea {
                            id: tabMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.tabSelected(tabItem.index)
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 11
                            anchors.rightMargin: 5
                            spacing: 6

                            Icon {
                                Layout.alignment: Qt.AlignVCenter
                                name: "file-text"
                                size: 13
                                color: tabItem.activeTab ? Theme.accent : Theme.textMuted
                            }

                            Text {
                                id: tabLabel
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignVCenter
                                LayoutMirroring.enabled: false
                                text: tabItem.tabTitle
                                elide: Text.ElideMiddle
                                horizontalAlignment: Text.AlignLeft
                                font.family: Theme.proseFont
                                font.pixelSize: 12
                                font.weight: tabItem.activeTab ? Font.DemiBold : Font.Medium
                                color: tabItem.activeTab ? Theme.text : Theme.textSecondary
                            }

                            Item {
                                Layout.alignment: Qt.AlignVCenter
                                Layout.preferredWidth: 20
                                Layout.preferredHeight: 20

                                Rectangle {
                                    anchors.centerIn: parent
                                    visible: tabItem.tabDirty && !tabMouse.containsMouse
                                    width: 7
                                    height: 7
                                    radius: 3.5
                                    color: Theme.accent
                                }

                                Rectangle {
                                    id: closeButton
                                    anchors.fill: parent
                                    visible: tabMouse.containsMouse
                                    radius: 5
                                    color: closeMouse.containsMouse ? Theme.pressed : "transparent"

                                    Icon {
                                        anchors.centerIn: parent
                                        name: "x"
                                        size: 11
                                        color: closeMouse.containsMouse ? Theme.text : Theme.textSecondary
                                    }

                                    MouseArea {
                                        id: closeMouse
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: root.tabCloseRequested(tabItem.index)
                                    }

                                    AppToolTip {
                                        anchorItem: closeButton
                                        hovered: closeMouse.containsMouse
                                        text: "Close tab  ·  Ctrl+W"
                                        delay: 500
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        IconButton {
            Layout.alignment: Qt.AlignVCenter
            buttonSize: 28
            iconSize: 14
            radius: 7
            icon: "plus"
            tooltip: "New tab  ·  Ctrl+N"
            onClicked: root.newTabRequested()
        }
    }
}
