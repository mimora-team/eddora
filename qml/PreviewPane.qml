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
    property var allBlocks: []
    property var collapsedHeadings: ({})
    property bool applyingScroll: false
    property bool pendingRebuild: false
    property int scrollToken: 0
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
        allBlocks = Parser.parse(sourceText, Theme.htmlPalette, { "baseUrl": baseUrl });
        applyVisibleBlocks();
    }

    function applyVisibleBlocks() {
        const hadBlocks = blocks.length > 0;
        const stayAtEnd = hadBlocks && scroll.atYEnd;
        const savedRatio = hadBlocks ? scrollRatio() : 0;
        const token = ++scrollToken;
        applyingScroll = true;
        const visible = PreviewModel.applyHeadingCollapse(allBlocks, collapsedHeadings);
        PreviewModel.updateBlocks(visible);
        blocks = visible;
        // Updating the model changes at most the edited block; keep the
        // viewport stable and avoid feeding that change back into the editor.
        Qt.callLater(function() {
            if (root.scrollToken !== token)
                return;
            if (hadBlocks)
                applyScrollRatio(stayAtEnd ? 1 : savedRatio);
            Qt.callLater(function() {
                if (root.scrollToken === token)
                    root.applyingScroll = false;
            });
        });
    }

    function toggleHeading(key) {
        if (!key)
            return;
        const next = Object.assign({}, collapsedHeadings);
        if (next[key])
            delete next[key];
        else
            next[key] = true;
        collapsedHeadings = next;
        applyVisibleBlocks();
    }

    function resetCollapsedHeadings() {
        const changed = Object.keys(collapsedHeadings).length > 0;
        collapsedHeadings = ({});
        if (changed && visible)
            applyVisibleBlocks();
    }

    function scheduleRebuild() {
        if (!visible) {
            pendingRebuild = true;
            return;
        }
        // Refresh live while typing; block updates are incremental so even a
        // short coalescing delay cannot cause the preview list to flicker.
        rebuildTimer.interval = 50;
        rebuildTimer.restart();
    }

    function firstVisibleIndex() {
        if (!scroll || blocks.length === 0)
            return -1;
        const x = Math.max(1, scroll.width / 2);
        const startY = scroll.contentY;
        // The top margin (28px) and inter-block spacing (12px) can sit under
        // the viewport's top edge; probe past them to find the first block.
        for (let dy = 0; dy <= 48; dy += 2) {
            const index = scroll.indexAt(x, startY + dy);
            if (index >= 0 && index < blocks.length)
                return index;
        }
        return -1;
    }

    function blockLine(index) {
        const block = blocks[index];
        return block && block.line !== undefined ? block.line : 0;
    }

    function blockLineSpan(index) {
        const start = blockLine(index);
        const next = index + 1 < blocks.length ? blockLine(index + 1) : start + 1;
        return Math.max(1, next - start);
    }

    function blockIndexForLine(line) {
        let low = 0;
        let high = blocks.length - 1;
        while (low < high) {
            const mid = Math.ceil((low + high) / 2);
            if (blockLine(mid) <= line)
                low = mid;
            else
                high = mid - 1;
        }
        return low;
    }

    function topSourceLine() {
        if (!scroll || blocks.length === 0)
            return 0;
        if (scroll.contentY <= -scroll.topMargin + 0.5)
            return blockLine(0);
        const index = firstVisibleIndex();
        if (index < 0)
            return blockLine(0);
        let fraction = 0;
        const item = scroll.itemAtIndex(index);
        if (item && item.height > 0) {
            fraction = (scroll.contentY - item.y) / item.height;
            fraction = Math.max(0, Math.min(1, fraction));
        }
        return blockLine(index) + fraction * blockLineSpan(index);
    }

    function applyScrollRatio(ratio) {
        if (!scroll || blocks.length === 0)
            return;
        const clamped = Math.max(0, Math.min(1, ratio));
        if (clamped <= 0) {
            scroll.positionViewAtBeginning();
            return;
        }
        if (clamped >= 1) {
            scroll.positionViewAtEnd();
            return;
        }
        const totalLines = Math.max(2, Doc.lineCount);
        const targetLine = clamped * (totalLines - 1);
        const index = blockIndexForLine(targetLine);
        if (index < 0 || index >= blocks.length)
            return;
        const fraction = Math.max(0, Math.min(1,
            (targetLine - blockLine(index)) / blockLineSpan(index)));
        scroll.positionViewAtIndex(index, ListView.Beginning);
        const item = scroll.itemAtIndex(index);
        if (item && item.height > 0 && fraction > 0)
            scroll.contentY += fraction * item.height;
    }

    function finishScrollToken(token) {
        Qt.callLater(function() {
            if (root.scrollToken === token)
                root.applyingScroll = false;
        });
    }

    function scrollToTop() {
        const token = ++scrollToken;
        applyingScroll = true;
        if (scroll)
            scroll.contentY = -scroll.topMargin;
        finishScrollToken(token);
    }

    // The ListView estimates contentHeight for uncreated delegates, so syncing
    // uses the source line at the viewport's top. Editor and preview then map
    // to the same document position even when block heights differ.
    function scrollRatio() {
        if (!scroll || blocks.length <= 1)
            return 0;
        if (scroll.atYBeginning || scroll.contentY <= -scroll.topMargin + 0.5)
            return 0;
        if (scroll.atYEnd)
            return 1;
        const totalLines = Math.max(2, Doc.lineCount);
        return Math.max(0, Math.min(1, topSourceLine() / (totalLines - 1)));
    }

    function setScrollRatio(ratio) {
        if (!scroll || blocks.length === 0)
            return;
        const token = ++scrollToken;
        applyingScroll = true;
        applyScrollRatio(ratio);
        finishScrollToken(token);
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
            cacheBuffer: 800
            reuseItems: true
            model: PreviewModel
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
                required property var block
                width: scroll.width
                height: blockView.height

                BlockView {
                    id: blockView
                    width: Math.max(160, Math.min(blockRow.width - (blockRow.width > 760 ? 104 : 44), 820))
                    anchors.horizontalCenter: parent.horizontalCenter
                    block: blockRow.block
                    onToggleCollapsed: root.toggleHeading(blockRow.block.headingKey)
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
                text: "Nothing to preview yet"
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                font.family: Theme.proseFont
                font.pixelSize: 17
                font.weight: Font.DemiBold
                color: Theme.previewHeading
            }

            Text {
                width: parent.width
                text: "Your Markdown will appear here as you type in the editor."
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
