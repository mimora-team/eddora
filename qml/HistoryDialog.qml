import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Local, git-like edit history for the active tab. Every snapshot is a full
// revision that can be previewed and restored without losing newer work.
Item {
    id: root
    property bool open: false
    property int selectedId: -1
    property string previewText: ""
    property var selectedEntry: null

    signal closeRequested()
    signal restored()

    anchors.fill: parent
    visible: open
    z: 1025

    function refreshSelection() {
        const entries = Doc.history;
        if (!entries || entries.length === 0) {
            selectedId = -1;
            previewText = "";
            selectedEntry = null;
            return;
        }
        let match = null;
        for (let i = 0; i < entries.length; ++i) {
            if (entries[i].id === root.selectedId) {
                match = entries[i];
                break;
            }
        }
        if (!match)
            match = entries[0];
        root.selectedId = match.id;
        root.selectedEntry = match;
        root.previewText = Doc.historyText(match.id);
    }

    function selectRevision(id) {
        root.selectedId = id;
        const entries = Doc.history;
        root.selectedEntry = null;
        for (let i = 0; i < entries.length; ++i) {
            if (entries[i].id === id) {
                root.selectedEntry = entries[i];
                break;
            }
        }
        root.previewText = id >= 0 ? Doc.historyText(id) : "";
    }

    onOpenChanged: {
        if (open)
            Qt.callLater(function() { root.refreshSelection(); });
    }

    Connections {
        target: Doc
        function onHistoryChanged() {
            if (root.open)
                root.refreshSelection();
        }
        function onTextLoaded(text) {
            if (root.open)
                root.refreshSelection();
        }
    }

    Rectangle {
        anchors.fill: parent
        color: Theme.overlay

        MouseArea {
            anchors.fill: parent
            onClicked: root.closeRequested()
        }
    }

    Rectangle {
        anchors.centerIn: parent
        width: Math.min(820, parent.width - 48)
        height: Math.min(600, parent.height - 48)
        radius: 18
        color: Theme.surface
        border.width: 1
        border.color: Theme.border

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 24
            spacing: 12

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Rectangle {
                    Layout.alignment: Qt.AlignVCenter
                    Layout.preferredWidth: 42
                    Layout.preferredHeight: 42
                    radius: 12
                    color: Theme.accentSoft
                    border.width: 1
                    border.color: Theme.accentBorder

                    Icon {
                        anchors.centerIn: parent
                        name: "clock"
                        size: 20
                        color: Theme.accent
                    }
                }

                Column {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignVCenter
                    spacing: 1

                    Text {
                        width: parent.width
                        text: "Edit history"
                        horizontalAlignment: Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 18
                        font.weight: Font.DemiBold
                        color: Theme.text
                    }

                    Text {
                        width: parent.width
                        text: "Snapshots are kept for this tab. Restoring adds a new revision so nothing is erased."
                        elide: Text.ElideRight
                        horizontalAlignment: Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 12
                        color: Theme.textMuted
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: Theme.border
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 14

                // Revision timeline: newest first.
                Rectangle {
                    Layout.fillHeight: true
                    Layout.preferredWidth: 284
                    radius: 12
                    color: Theme.surfaceAlt
                    border.width: 1
                    border.color: Theme.border
                    clip: true

                    Text {
                        anchors.centerIn: parent
                        visible: !Doc.history || Doc.history.length === 0
                        width: parent.width - 32
                        text: "No snapshots yet. Start typing and a revision will be saved automatically."
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignHCenter
                        font.family: Theme.proseFont
                        font.pixelSize: 12
                        color: Theme.textMuted
                    }

                    Flickable {
                        id: historyFlick
                        anchors.fill: parent
                        anchors.margins: 6
                        clip: true
                        contentWidth: width
                        contentHeight: historyColumn.height
                        boundsBehavior: Flickable.StopAtBounds
                        flickableDirection: Flickable.VerticalFlick
                        interactive: contentHeight > height
                        ScrollBar.vertical: AppScrollBar {
                            policy: ScrollBar.AsNeeded
                        }

                        Column {
                            id: historyColumn
                            width: historyFlick.width
                            spacing: 4

                            Repeater {
                                model: Doc.history
                                delegate: Rectangle {
                                    id: historyRow
                                    required property var modelData
                                    readonly property bool selected: root.selectedId === modelData.id
                                    width: historyColumn.width
                                    height: 68
                                    radius: 9
                                    color: selected ? Theme.accentSoft
                                                    : (rowMouse.containsMouse ? Theme.hover : "transparent")
                                    border.width: selected ? 1 : 0
                                    border.color: Theme.accentBorder
                                    Behavior on color { ColorAnimation { duration: 100 } }

                                    Column {
                                        anchors.fill: parent
                                        anchors.leftMargin: 10
                                        anchors.rightMargin: 10
                                        anchors.topMargin: 7
                                        spacing: 2

                                        RowLayout {
                                            width: parent.width
                                            spacing: 6

                                            Text {
                                                Layout.fillWidth: true
                                                text: historyRow.modelData.label
                                                elide: Text.ElideRight
                                                horizontalAlignment: Text.AlignLeft
                                                LayoutMirroring.enabled: false
                                                font.family: Theme.proseFont
                                                font.pixelSize: 12
                                                font.weight: Font.DemiBold
                                                color: historyRow.selected ? Theme.accent : Theme.text
                                            }

                                            Text {
                                                visible: historyRow.modelData.latest === true
                                                text: "LATEST"
                                                font.family: Theme.proseFont
                                                font.pixelSize: 8
                                                font.weight: Font.Bold
                                                font.letterSpacing: 0.8
                                                color: Theme.gold
                                            }
                                        }

                                        Text {
                                            width: parent.width
                                            text: historyRow.modelData.time
                                            elide: Text.ElideRight
                                            horizontalAlignment: Text.AlignLeft
                                            LayoutMirroring.enabled: false
                                            font.family: Theme.proseFont
                                            font.pixelSize: 10
                                            color: Theme.textMuted
                                        }

                                        RowLayout {
                                            width: parent.width
                                            spacing: 8

                                            Text {
                                                text: "+" + historyRow.modelData.added
                                                visible: historyRow.modelData.added > 0
                                                font.family: Theme.proseFont
                                                font.pixelSize: 10
                                                font.weight: Font.Medium
                                                color: Theme.link
                                            }

                                            Text {
                                                text: "−" + historyRow.modelData.removed
                                                visible: historyRow.modelData.removed > 0
                                                font.family: Theme.proseFont
                                                font.pixelSize: 10
                                                font.weight: Font.Medium
                                                color: Theme.danger
                                            }

                                            Text {
                                                Layout.fillWidth: true
                                                text: historyRow.modelData.lines
                                                      + (historyRow.modelData.lines === 1 ? " line" : " lines")
                                                elide: Text.ElideRight
                                                horizontalAlignment: Text.AlignRight
                                                LayoutMirroring.enabled: false
                                                font.family: Theme.proseFont
                                                font.pixelSize: 10
                                                color: Theme.textMuted
                                            }
                                        }
                                    }

                                    MouseArea {
                                        id: rowMouse
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: root.selectRevision(historyRow.modelData.id)
                                    }
                                }
                            }
                        }
                    }
                }

                // Selected snapshot preview.
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: 12
                    color: Theme.editorBg
                    border.width: 1
                    border.color: Theme.border
                    clip: true

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 8

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8

                            Text {
                                Layout.fillWidth: true
                                text: root.selectedEntry ? root.selectedEntry.label : "Snapshot preview"
                                elide: Text.ElideRight
                                horizontalAlignment: Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 13
                                font.weight: Font.DemiBold
                                color: Theme.text
                            }

                            Text {
                                visible: root.selectedEntry !== null
                                text: root.selectedEntry
                                      ? root.selectedEntry.words + (root.selectedEntry.words === 1 ? " word" : " words")
                                      : ""
                                font.family: Theme.proseFont
                                font.pixelSize: 11
                                color: Theme.textMuted
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 1
                            color: Theme.border
                        }

                        Flickable {
                            id: previewFlick
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true
                            contentWidth: width
                            contentHeight: previewEditor.height
                            boundsBehavior: Flickable.StopAtBounds
                            flickableDirection: Flickable.VerticalFlick
                            ScrollBar.vertical: AppScrollBar {
                                policy: ScrollBar.AsNeeded
                            }

                            TextArea {
                                id: previewEditor
                                width: previewFlick.width
                                text: root.previewText
                                readOnly: true
                                activeFocusOnPress: true
                                selectByMouse: true
                                wrapMode: TextEdit.Wrap
                                textFormat: TextEdit.PlainText
                                background: null
                                padding: 0
                                font.family: Theme.proseFont
                                font.pixelSize: 13
                                color: Theme.text
                                selectionColor: Theme.selection
                                selectedTextColor: Theme.selectionText
                                placeholderText: "This snapshot is empty."
                                placeholderTextColor: Theme.textMuted
                            }
                        }
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: Theme.border
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                AppButton {
                    label: "Save snapshot"
                    icon: "plus"
                    onClicked: {
                        Doc.createHistorySnapshot();
                        root.refreshSelection();
                    }
                }

                Item { Layout.fillWidth: true }

                AppButton {
                    label: "Restore this version"
                    icon: "restore"
                    variant: "primary"
                    enabled: root.selectedId >= 0 && root.previewText !== Doc.text
                    onClicked: {
                        if (Doc.restoreHistoryRevision(root.selectedId))
                            root.restored();
                    }
                }

                AppButton {
                    label: "Close"
                    variant: "ghost"
                    onClicked: root.closeRequested()
                }
            }
        }
    }
}
