import QtQuick
import QtQuick.Controls

// Fenced code block. Code is always rendered left-to-right, even inside an
// RTL document, and can scroll horizontally without wrapping.
Rectangle {
    id: root
    property var block: ({})
    property bool copied: false

    readonly property string code: block && block.code !== undefined ? block.code : ""
    readonly property string language: block && block.lang ? block.lang : ""
    readonly property string languageLabel: language.length > 0 ? language.toUpperCase() : "CODE"

    width: parent ? parent.width : 420
    implicitHeight: column.implicitHeight
    height: implicitHeight
    radius: 11
    color: Theme.codeBg
    border.width: 1
    border.color: Theme.codeBorder
    clip: true

    onCodeChanged: copied = false

    Column {
        id: column
        width: parent.width
        spacing: 0

        // Header strip
        Rectangle {
            width: parent.width
            height: 36
            color: Theme.codeHeader

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: 1
                color: Theme.codeBorder
            }

            Item {
                anchors.fill: parent
                anchors.leftMargin: 14
                anchors.rightMargin: 8

                Row {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 9

                    Row {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 5
                        Repeater {
                            model: 3
                            delegate: Rectangle {
                                required property int index
                                width: 8
                                height: 8
                                radius: 4
                                color: index === 0 ? Theme.codeGold : Theme.alpha(Theme.codeMuted, 0.45)
                            }
                        }
                    }

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: root.languageLabel
                        font.family: Theme.monoFont
                        font.pixelSize: 11
                        font.weight: Font.DemiBold
                        font.letterSpacing: 0.9
                        color: Theme.codeMuted
                    }
                }

                Rectangle {
                    id: copyButton
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: copyRow.implicitWidth + 18
                    height: 26
                    radius: 7
                    color: copyMouse.containsMouse ? Theme.codeHover : "transparent"
                    Behavior on color { ColorAnimation { duration: 110 } }

                    Row {
                        id: copyRow
                        anchors.centerIn: parent
                        spacing: 5

                        Icon {
                            anchors.verticalCenter: parent.verticalCenter
                            name: root.copied ? "check" : "copy"
                            size: 13
                            color: root.copied ? Theme.codeGold : Theme.codeMuted
                        }

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: root.copied ? "Copied" : "Copy"
                            font.family: Theme.proseFont
                            font.pixelSize: 12
                            font.weight: Font.Medium
                            color: root.copied ? Theme.codeGold : Theme.codeMuted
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

                    ToolTip {
                        id: copyTip
                        visible: copyMouse.containsMouse
                        delay: 550
                        text: "Copy code"
                        font.family: Theme.proseFont
                        font.pixelSize: 12
                        padding: 0
                        background: Rectangle {
                            color: Theme.tooltipBg
                            radius: 7
                            implicitWidth: copyTipLabel.implicitWidth + 20
                            implicitHeight: copyTipLabel.implicitHeight + 12
                        }
                        contentItem: Text {
                            id: copyTipLabel
                            text: copyTip.text
                            color: Theme.tooltipText
                            font: copyTip.font
                        }
                    }
                }
            }
        }

        // Code body: forced LTR through LRM prefixes in the generated HTML and
        // an explicit left alignment, independent of the app's LayoutMirroring.
        Flickable {
            id: flick
            width: parent.width
            height: codeText.implicitHeight + 28
            contentWidth: Math.max(width, codeText.implicitWidth + 36)
            contentHeight: height
            flickableDirection: Flickable.HorizontalFlick
            boundsBehavior: Flickable.StopAtBounds
            clip: true
            LayoutMirroring.enabled: false

            Text {
                id: codeText
                x: 18
                y: 14
                text: root.block && root.block.html !== undefined ? root.block.html : ""
                textFormat: Text.RichText
                wrapMode: Text.NoWrap
                font.family: Theme.monoFont
                font.pixelSize: Math.max(11, App.fontSize - 2)
                color: Theme.codeText
                horizontalAlignment: Text.AlignLeft
                lineHeight: 1.45
                LayoutMirroring.enabled: false
            }

            ScrollBar.horizontal: AppScrollBar {
                id: hbar
                policy: flick.contentWidth > flick.width + 1 ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
                barColor: Theme.codeScrollbar
                activeColor: Theme.codeGold
            }
        }
    }

    Timer {
        id: copyTimer
        interval: 1600
        onTriggered: root.copied = false
    }
}
