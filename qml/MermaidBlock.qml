import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Mermaid diagram card. The parser renders ```` ```mermaid ```` fences to
// self-contained SVG; diagrams stay LTR and left-aligned like code even inside
// RTL documents, while errors fall back to the source so the fence is never
// lost.
Rectangle {
    id: root
    property var block: ({})
    property bool copied: false

    readonly property string code: block && block.code !== undefined ? block.code : ""
    readonly property string svgUrl: block && block.svgUrl !== undefined ? block.svgUrl : ""
    readonly property string error: block && block.error !== undefined ? block.error : ""
    readonly property bool hasDiagram: svgUrl.length > 0
    readonly property real naturalWidth: block && block.svgWidth > 0 ? block.svgWidth : 420
    readonly property real naturalHeight: block && block.svgHeight > 0 ? block.svgHeight : 240
    readonly property real displayWidth: Math.min(Math.max(180, width - 32),
                                                  Math.max(180, naturalWidth))
    readonly property real displayHeight: naturalHeight * (displayWidth / Math.max(1, naturalWidth))

    width: parent ? parent.width : 420
    implicitHeight: column.implicitHeight
    height: implicitHeight
    radius: 11
    color: Theme.previewSurface
    border.width: 1
    border.color: Theme.previewBorder
    clip: true
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: false

    onCodeChanged: copied = false

    Column {
        id: column
        width: parent.width
        spacing: 0

        // Header strip
        Rectangle {
            width: parent.width
            height: 36
            color: Theme.previewTableHeader

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: 1
                color: Theme.previewBorder
            }

            Item {
                anchors.fill: parent
                anchors.leftMargin: 14
                anchors.rightMargin: 8

                Row {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 8

                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        name: "sparkles"
                        size: 13
                        color: Theme.previewGold
                    }

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: "MERMAID"
                        font.family: Theme.monoFont
                        font.pixelSize: 11
                        font.weight: Font.DemiBold
                        font.letterSpacing: 0.9
                        color: Theme.previewSecondary
                    }
                }

                Rectangle {
                    id: copyButton
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: copyRow.implicitWidth + 18
                    height: 26
                    radius: 7
                    color: copyMouse.containsMouse ? Theme.previewHover : "transparent"
                    Behavior on color { ColorAnimation { duration: 110 } }

                    Row {
                        id: copyRow
                        anchors.centerIn: parent
                        spacing: 5

                        Icon {
                            anchors.verticalCenter: parent.verticalCenter
                            name: root.copied ? "check" : "copy"
                            size: 13
                            color: root.copied ? Theme.previewGoldStrong : Theme.previewSecondary
                        }

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: root.copied ? "Copied" : "Copy"
                            font.family: Theme.proseFont
                            font.pixelSize: 12
                            font.weight: Font.Medium
                            color: root.copied ? Theme.previewGoldStrong : Theme.previewSecondary
                        }
                    }

                    MouseArea {
                        id: copyMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            App.copyText(root.code, false);
                            root.copied = true;
                            copyTimer.restart();
                        }
                    }

                    AppToolTip {
                        anchorItem: copyButton
                        hovered: copyMouse.containsMouse
                        text: "Copy Mermaid source"
                        delay: 550
                    }
                }
            }
        }

        // Diagram or source fallback
        Item {
            width: parent.width
            height: root.hasDiagram ? root.displayHeight + 36 : errorColumn.implicitHeight + 28

            Image {
                visible: root.hasDiagram
                anchors.horizontalCenter: parent.horizontalCenter
                y: 18
                width: root.displayWidth
                height: root.displayHeight
                source: root.svgUrl
                sourceSize.width: Math.max(1, Math.ceil(root.displayWidth * 2))
                sourceSize.height: Math.max(1, Math.ceil(root.displayHeight * 2))
                fillMode: Image.PreserveAspectFit
                asynchronous: false
                smooth: true
                LayoutMirroring.enabled: false
            }

            Column {
                id: errorColumn
                visible: !root.hasDiagram
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                anchors.topMargin: 14
                spacing: 8

                Row {
                    spacing: 7

                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        name: "circle-alert"
                        size: 14
                        color: Theme.previewGoldStrong
                    }

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Mermaid diagram could not be rendered"
                        font.family: Theme.proseFont
                        font.pixelSize: 13
                        font.weight: Font.DemiBold
                        color: Theme.previewHeading
                    }
                }

                Text {
                    width: parent.width
                    visible: root.error.length > 0
                    text: root.error
                    wrapMode: Text.Wrap
                    font.family: Theme.monoFont
                    font.pixelSize: 11
                    color: Theme.previewSecondary
                    lineHeight: 1.1
                }

                Text {
                    width: parent.width
                    text: root.code
                    wrapMode: Text.Wrap
                    font.family: Theme.monoFont
                    font.pixelSize: Math.max(11, App.fontSize - 2)
                    color: Theme.previewText
                    lineHeight: 1.35
                }
            }
        }
    }

    Timer {
        id: copyTimer
        interval: 1600
        onTriggered: root.copied = false
    }
}
