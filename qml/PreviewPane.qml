import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Live rendered preview. Markdown is parsed off the QML binding graph and the
// resulting block model is rendered by virtualized BlockView delegates.
Rectangle {
    id: root
    property string sourceText: ""
    property string baseUrl: ""
    property var blocks: []
    property bool applyingScroll: false
    property bool pendingRebuild: false
    readonly property bool paneRtl: Theme.previewRtl

    signal userScrolled()

    // These triggers cause the preview to re-parse when the theme or font size changes.
    property bool darkMode: Theme.dark
    property int fontPx: App.fontSize
    onDarkModeChanged: scheduleRebuild()
    onFontPxChanged: scheduleRebuild()
    onSourceTextChanged: scheduleRebuild()
    onBaseUrlChanged: scheduleRebuild()
    onVisibleChanged: {
        if (visible && pendingRebuild)
            rebuild();
    }

    radius: 14
    color: Theme.previewBg
    border.width: 1
    border.color: Theme.previewBorder
    clip: true

    function rebuild() {
        rebuildTimer.stop();
        if (!visible) {
            pendingRebuild = true;
            return;
        }
        pendingRebuild = false;
        blocks = Parser.parse(sourceText, Theme.htmlPalette, { "baseUrl": baseUrl });
    }

    function scheduleRebuild() {
        if (!visible) {
            pendingRebuild = true;
            return;
        }
        const length = sourceText.length;
        // Keep the editor responsive on large documents while still refreshing
        // the preview promptly after typing pauses.
        rebuildTimer.interval = length > 200000 ? 220 : (length > 80000 ? 140 : 65);
        rebuildTimer.restart();
    }

    function scrollToTop() {
        applyingScroll = true;
        scroll.contentY = 0;
        applyingScroll = false;
    }

    function scrollRatio() {
        const maxY = scroll.contentHeight - scroll.height;
        if (maxY <= 0)
            return 0;
        return Math.max(0, Math.min(1, scroll.contentY / maxY));
    }

    function setScrollRatio(ratio) {
        const maxY = Math.max(0, scroll.contentHeight - scroll.height);
        const clamped = Math.max(0, Math.min(1, ratio));
        applyingScroll = true;
        scroll.contentY = clamped * maxY;
        applyingScroll = false;
    }

    Component.onCompleted: {
        if (visible)
            rebuild();
        else
            pendingRebuild = true;
    }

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

            IconButton {
                Layout.alignment: Qt.AlignVCenter
                buttonSize: 26
                iconSize: 14
                radius: 7
                icon: "arrow-up-down"
                tooltip: App.syncScroll ? "Scroll sync is on (click to turn off)" : "Scroll sync is off (click to turn on)"
                active: App.syncScroll
                showActive: App.syncScroll
                onClicked: App.toggleSyncScroll()
            }
        }
    }

    // Document: a virtualized ListView keeps large documents fast; contentHeight
    // is computed from the delegates and the attached themed ScrollBar tracks
    // and drags reliably.
    Item {
        id: previewArea
        anchors.top: paneHeader.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        ListView {
            id: scroll
            anchors.fill: parent
            visible: root.blocks.length > 0
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            flickableDirection: Flickable.VerticalFlick
            interactive: contentHeight > height
            spacing: 12
            topMargin: 28
            bottomMargin: 72
            cacheBuffer: 600
            model: root.blocks
            onContentYChanged: {
                if (!root.applyingScroll)
                    root.userScrolled();
            }
            ScrollBar.vertical: AppScrollBar {
                policy: ScrollBar.AsNeeded
                barColor: Theme.previewScrollbar
                activeColor: Theme.previewGold
            }

            delegate: Item {
                id: blockRow
                required property var modelData
                width: scroll.width
                height: blockView.height

                BlockView {
                    id: blockView
                    width: Math.max(160, Math.min(blockRow.width - (blockRow.width > 760 ? 104 : 44), 820))
                    anchors.horizontalCenter: parent.horizontalCenter
                    block: blockRow.modelData
                }
            }
        }

        // Empty state
        Column {
            visible: root.blocks.length === 0
            anchors.horizontalCenter: parent.horizontalCenter
            y: Math.max(70, Math.min(previewArea.height * 0.22, 190))
            width: Math.min(previewArea.width - 48, 360)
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
                text: root.paneRtl ? "ابدأ الكتابة" : "Nothing to preview yet"
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                font.family: Theme.proseFont
                font.pixelSize: 17
                font.weight: Font.DemiBold
                color: Theme.previewHeading
            }

            Text {
                width: parent.width
                text: root.paneRtl ? "ستظهر معاينة Markdown هنا أثناء كتابتك."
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
