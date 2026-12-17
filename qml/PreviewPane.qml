import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Live rendered preview. Markdown is parsed off the QML binding graph and the
// resulting block model is rendered by BlockView delegates.
Rectangle {
    id: root
    property string sourceText: ""
    property string baseUrl: ""
    property var blocks: []

    // These triggers cause the preview to re-parse when the theme or font size changes.
    property bool darkMode: Theme.dark
    property int fontPx: App.fontSize
    onDarkModeChanged: scheduleRebuild()
    onFontPxChanged: scheduleRebuild()
    onSourceTextChanged: scheduleRebuild()
    onBaseUrlChanged: scheduleRebuild()

    radius: 14
    color: Theme.previewBg
    border.width: 1
    border.color: Theme.previewBorder
    clip: true
    LayoutMirroring.enabled: Theme.rtl
    LayoutMirroring.childrenInherit: true

    function rebuild() {
        rebuildTimer.stop();
        blocks = Parser.parse(sourceText, Theme.htmlPalette, { "baseUrl": baseUrl });
    }

    function scheduleRebuild() {
        rebuildTimer.restart();
    }

    function scrollToTop() {
        scroll.contentY = 0;
    }

    Component.onCompleted: rebuild()

    Timer {
        id: rebuildTimer
        interval: 65
        repeat: false
        onTriggered: root.rebuild()
    }

    // Pane header
    Rectangle {
        id: paneHeader
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 42
        color: "transparent"

        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: Theme.previewBorder
            opacity: 0.75
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 16
            anchors.rightMargin: 14
            spacing: 8

            Row {
                Layout.alignment: Qt.AlignVCenter
                spacing: 7

                Icon {
                    anchors.verticalCenter: parent.verticalCenter
                    name: "eye"
                    size: 14
                    color: Theme.previewSecondary
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "PREVIEW"
                    font.family: Theme.proseFont
                    font.pixelSize: 11
                    font.weight: Font.DemiBold
                    font.letterSpacing: 1.4
                    color: Theme.previewSecondary
                }
            }

            Item { Layout.fillWidth: true }

            Rectangle {
                Layout.alignment: Qt.AlignVCenter
                visible: Theme.rtl
                width: rtlBadge.implicitWidth + 16
                height: 21
                radius: 6
                color: Theme.previewGoldSoft
                border.width: 1
                border.color: Theme.previewGoldBorder

                Text {
                    id: rtlBadge
                    anchors.centerIn: parent
                    text: "RTL"
                    font.family: Theme.proseFont
                    font.pixelSize: 10
                    font.weight: Font.DemiBold
                    font.letterSpacing: 0.6
                    color: Theme.previewGoldStrong
                }
            }

            Text {
                Layout.alignment: Qt.AlignVCenter
                visible: !Theme.rtl
                text: "LTR"
                font.family: Theme.proseFont
                font.pixelSize: 10
                font.weight: Font.DemiBold
                font.letterSpacing: 0.6
                color: Theme.previewMuted
            }
        }
    }

    // Document: a plain Flickable keeps contentHeight explicit and lets the
    // attached themed ScrollBar track and drag reliably in both directions.
    Flickable {
        id: scroll
        anchors.top: paneHeader.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        clip: true
        contentWidth: width
        contentHeight: Math.max(height, contentColumn.height + 72)
        boundsBehavior: Flickable.StopAtBounds
        flickableDirection: Flickable.VerticalFlick
        interactive: contentHeight > height
        ScrollBar.vertical: AppScrollBar {
            policy: ScrollBar.AsNeeded
            barColor: Theme.previewScrollbar
            activeColor: Theme.previewGold
        }

        Item {
            id: canvas
            width: scroll.width
            height: scroll.contentHeight

            Column {
                id: contentColumn
                width: Math.max(160, Math.min(canvas.width - (canvas.width > 760 ? 104 : 44), 820))
                anchors.horizontalCenter: parent.horizontalCenter
                y: 28
                spacing: 12

                Repeater {
                    model: root.blocks
                    delegate: BlockView {
                        width: contentColumn.width
                        block: modelData
                    }
                }
            }

            // Empty state
            Column {
                visible: root.blocks.length === 0
                anchors.horizontalCenter: parent.horizontalCenter
                y: Math.max(70, Math.min(canvas.height * 0.22, 190))
                width: Math.min(canvas.width - 48, 360)
                spacing: 12

                Rectangle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 56
                    height: 56
                    radius: 16
                    color: Theme.previewSurface
                    border.width: 1
                    border.color: Theme.previewBorder

                    Icon {
                        anchors.centerIn: parent
                        name: "file-text"
                        size: 24
                        color: Theme.previewMuted
                    }
                }

                Text {
                    width: parent.width
                    text: Theme.rtl ? "ابدأ الكتابة" : "Nothing to preview yet"
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    font.family: Theme.proseFont
                    font.pixelSize: 17
                    font.weight: Font.DemiBold
                    color: Theme.previewHeading
                }

                Text {
                    width: parent.width
                    text: Theme.rtl ? "ستظهر معاينة Markdown هنا أثناء كتابتك."
                                   : "Your Markdown will appear here as you type in the editor."
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    font.family: Theme.proseFont
                    font.pixelSize: 13
                    color: Theme.previewSecondary
                    lineHeight: 1.05
                }
            }
        }
    }
}
