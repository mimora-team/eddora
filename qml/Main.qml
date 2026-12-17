import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

Window {
    id: window

    width: 1360
    height: 860
    minimumWidth: 1024
    minimumHeight: 640
    visible: true
    color: Theme.window
    title: (Doc.dirty ? "• " : "") + Doc.fileName + " — Eddora"
    flags: Qt.Window | Qt.FramelessWindowHint

    readonly property int headerHeight: 54
    readonly property int toolbarHeight: 50
    readonly property int statusHeight: 34
    readonly property int windowControlsWidth: 132
    readonly property int brandMenuWidth: 316
    readonly property bool formatsEnabled: App.viewMode !== "preview"
    readonly property bool overlayOpen: confirmOpen || aboutOpen
    readonly property bool modalBlocking: overlayOpen || brandMenuOpen

    property bool forceClose: false
    property bool brandMenuOpen: false
    property real brandMenuX: 20
    property real brandMenuY: 64
    property bool confirmOpen: false
    property var pendingAction: null
    property var pendingAfterSave: null
    property bool aboutOpen: false
    property string toastMessage: ""
    property bool toastIsError: false

    // -----------------------------------------------------------------------
    // Window and document helpers
    // -----------------------------------------------------------------------

    function toggleMaximize() {
        if (window.visibility === Window.Maximized)
            window.showNormal();
        else
            window.showMaximized();
    }

    function formatNumber(value) {
        return String(value).replace(/\B(?=(\d{3})+(?!\d))/g, ",");
    }

    function fileNameOf(path) {
        const parts = String(path).split(/[\\/]/);
        return parts[parts.length - 1];
    }

    function folderOf(path) {
        const s = String(path);
        const i = Math.max(s.lastIndexOf("/"), s.lastIndexOf("\\"));
        return i > 0 ? s.substring(0, i) : "";
    }

    function showToast(message, isError) {
        toastMessage = message;
        toastIsError = isError === true;
        toast.opacity = 1.0;
        toastTimer.restart();
    }

    function setViewMode(mode) {
        App.viewMode = mode;
        if (mode !== "preview") {
            Qt.callLater(function() { editorPane.focusEditor(); });
        }
    }

    function runFormat(command) {
        if (!formatsEnabled)
            return;
        editorPane.applyCommand(command);
    }

    function openBrandMenu() {
        const p = brandButton.mapToItem(shell, 0, 0);
        let targetX = Theme.rtl ? p.x + brandButton.width - brandMenuWidth : p.x;
        targetX = Math.max(12, Math.min(targetX, shell.width - brandMenuWidth - 12));
        brandMenuX = targetX;
        brandMenuY = p.y + brandButton.height + 8;
        brandMenuOpen = true;
    }

    function closeOverlays() {
        if (confirmOpen) {
            confirmOpen = false;
            pendingAction = null;
            pendingAfterSave = null;
        }
        aboutOpen = false;
        brandMenuOpen = false;
        if (App.viewMode !== "preview")
            Qt.callLater(function() { editorPane.focusEditor(); });
    }

    // -----------------------------------------------------------------------
    // Unsaved-changes guard and file actions
    // -----------------------------------------------------------------------

    function guardUnsaved(action) {
        if (!Doc.dirty) {
            action();
            return;
        }
        pendingAction = action;
        confirmOpen = true;
    }

    function cancelConfirm() {
        confirmOpen = false;
        pendingAction = null;
        pendingAfterSave = null;
        if (App.viewMode !== "preview")
            Qt.callLater(function() { editorPane.focusEditor(); });
    }

    function confirmDiscard() {
        confirmOpen = false;
        const action = pendingAction;
        pendingAction = null;
        pendingAfterSave = null;
        if (action)
            action();
    }

    function confirmSave() {
        confirmOpen = false;
        const action = pendingAction;
        pendingAction = null;
        saveDocument(action);
    }

    function prepareSaveDialog() {
        saveDialog.selectedFile = Doc.suggestedSaveUrl();
    }

    function saveDocument(afterSave) {
        if (Doc.filePath.length > 0) {
            if (Doc.saveFile()) {
                showToast("Saved " + Doc.fileName);
                if (afterSave)
                    afterSave();
            }
            return;
        }
        pendingAfterSave = afterSave || null;
        prepareSaveDialog();
        saveDialog.open();
    }

    function saveAsDocument() {
        pendingAfterSave = null;
        prepareSaveDialog();
        saveDialog.open();
    }

    function handleSaveAccepted() {
        const action = pendingAfterSave;
        pendingAfterSave = null;
        if (Doc.saveFile(saveDialog.selectedFile)) {
            showToast("Saved " + Doc.fileName);
            if (action)
                action();
        }
    }

    function beginNew() {
        brandMenuOpen = false;
        guardUnsaved(function() {
            Doc.newDocument();
            Qt.callLater(function() {
                previewPane.scrollToTop();
                if (App.viewMode !== "preview")
                    editorPane.focusEditor();
            });
        });
    }

    function beginOpenDialog() {
        brandMenuOpen = false;
        guardUnsaved(function() { openDialog.open(); });
    }

    function afterDocumentLoaded() {
        Qt.callLater(function() {
            previewPane.scrollToTop();
            if (App.viewMode !== "preview")
                editorPane.focusEditor();
        });
    }

    function loadRecent(path) {
        brandMenuOpen = false;
        guardUnsaved(function() {
            if (Doc.loadFilePath(path))
                afterDocumentLoaded();
        });
    }

    function loadSample(language) {
        brandMenuOpen = false;
        guardUnsaved(function() {
            Doc.loadWelcome(language);
            afterDocumentLoaded();
            showToast(language === "en" ? "Loaded English sample" : "Loaded Arabic sample");
        });
    }

    onClosing: function(close) {
        if (!forceClose && Doc.dirty) {
            close.accepted = false;
            guardUnsaved(function() {
                forceClose = true;
                window.close();
            });
        }
    }

    Component.onCompleted: {
        const s = window.screen;
        if (s && s.desktopAvailableWidth > 0) {
            const targetWidth = Math.max(window.minimumWidth, Math.min(window.width, s.desktopAvailableWidth - 48));
            const targetHeight = Math.max(window.minimumHeight, Math.min(window.height, s.desktopAvailableHeight - 72));
            window.width = targetWidth;
            window.height = targetHeight;
            window.x = s.virtualX + Math.round((s.desktopAvailableWidth - targetWidth) / 2);
            window.y = s.virtualY + Math.round((s.desktopAvailableHeight - targetHeight) / 2);
        }
        editorPane.loadText(Doc.text);
        Qt.callLater(function() {
            previewPane.scrollToTop();
            if (App.viewMode !== "preview")
                editorPane.focusEditor();
        });
    }

    Connections {
        target: Doc
        function onTextLoaded(text) {
            editorPane.loadText(text);
        }
        function onErrorOccurred(message) {
            window.showToast(message, true);
        }
    }

    Connections {
        target: App
        function onNotifyRequested(message) {
            window.showToast(message, false);
        }
    }

    // -----------------------------------------------------------------------
    // Shortcuts
    // -----------------------------------------------------------------------

    Shortcut { sequence: StandardKey.New; enabled: !window.modalBlocking; onActivated: window.beginNew() }
    Shortcut { sequence: StandardKey.Open; enabled: !window.modalBlocking; onActivated: window.beginOpenDialog() }
    Shortcut { sequence: StandardKey.Save; enabled: !window.modalBlocking; onActivated: window.saveDocument() }
    Shortcut { sequence: StandardKey.SaveAs; enabled: !window.modalBlocking; onActivated: window.saveAsDocument() }
    Shortcut { sequence: StandardKey.Quit; enabled: !window.modalBlocking; onActivated: window.close() }

    Shortcut { sequence: "Ctrl+B"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("bold") }
    Shortcut { sequence: "Ctrl+I"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("italic") }
    Shortcut { sequence: "Ctrl+K"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("link") }
    Shortcut { sequence: "Ctrl+E"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("inlineCode") }
    Shortcut { sequence: "Ctrl+Shift+E"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("codeblock") }

    Shortcut { sequence: "Ctrl+Shift+X"; enabled: !window.modalBlocking; onActivated: App.cycleDirection() }
    Shortcut { sequence: "Ctrl+Shift+D"; enabled: !window.modalBlocking; onActivated: App.toggleTheme() }
    Shortcut { sequence: "Ctrl+1"; enabled: !window.modalBlocking; onActivated: window.setViewMode("edit") }
    Shortcut { sequence: "Ctrl+2"; enabled: !window.modalBlocking; onActivated: window.setViewMode("split") }
    Shortcut { sequence: "Ctrl+3"; enabled: !window.modalBlocking; onActivated: window.setViewMode("preview") }
    Shortcut { sequence: "Ctrl+="; enabled: !window.modalBlocking; onActivated: App.zoomIn() }
    Shortcut { sequence: "Ctrl+-"; enabled: !window.modalBlocking; onActivated: App.zoomOut() }
    Shortcut { sequence: "Ctrl+0"; enabled: !window.modalBlocking; onActivated: App.resetZoom() }
    Shortcut { sequence: "Escape"; enabled: window.brandMenuOpen || window.overlayOpen; onActivated: window.closeOverlays() }

    // -----------------------------------------------------------------------
    // File dialogs
    // -----------------------------------------------------------------------

    FileDialog {
        id: openDialog
        title: "Open Markdown file"
        fileMode: FileDialog.OpenFile
        nameFilters: ["Markdown files (*.md *.markdown *.mdown *.mkd)", "Text files (*.txt)", "All files (*)"]
        currentFolder: Doc.folderUrl
        onAccepted: {
            window.brandMenuOpen = false;
            if (Doc.loadFile(selectedFile))
                window.afterDocumentLoaded();
        }
    }

    FileDialog {
        id: saveDialog
        title: "Save Markdown file"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "md"
        nameFilters: ["Markdown files (*.md)", "All files (*)"]
        currentFolder: Doc.folderUrl
        onAccepted: window.handleSaveAccepted()
        onRejected: window.pendingAfterSave = null
    }

    // -----------------------------------------------------------------------
    // Root surface
    // -----------------------------------------------------------------------
    Rectangle {
        id: shell
        anchors.fill: parent
        color: Theme.window

        // Quiet fjord-blue ambient light behind the header.
        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 190
            gradient: Gradient {
                GradientStop { position: 0.0; color: Theme.alpha(Theme.fjordBlue, Theme.dark ? 0.16 : 0.06) }
                GradientStop { position: 1.0; color: "transparent" }
            }
        }

        // ===================================================================
        // Header row: brand, document, view mode, direction, theme, captions
        // ===================================================================
        Item {
            id: headerRow
            x: 0
            y: 0
            width: shell.width - window.windowControlsWidth
            height: window.headerHeight
            LayoutMirroring.enabled: Theme.rtl
            LayoutMirroring.childrenInherit: true

            MouseArea {
                anchors.fill: parent
                onPressed: window.startSystemMove()
                onDoubleClicked: window.toggleMaximize()
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 12
                spacing: 10
                z: 1

                // Start cluster: brand + current file
                Item {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 120
                    Layout.fillHeight: true

                    Row {
                        anchors.left: parent.left
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 9

                        Rectangle {
                            id: brandButton
                            width: brandRow.implicitWidth + 16
                            height: 34
                            radius: 9
                            color: brandMouse.containsMouse || window.brandMenuOpen ? Theme.hover : "transparent"
                            Behavior on color { ColorAnimation { duration: 110 } }

                            Row {
                                id: brandRow
                                anchors.centerIn: parent
                                spacing: 8

                                Image {
                                    anchors.verticalCenter: parent.verticalCenter
                                    source: Theme.dark ? "qrc:/icons/eddora-icon-light.svg"
                                                       : "qrc:/icons/eddora-icon-dark.svg"
                                    sourceSize.width: 64
                                    sourceSize.height: 64
                                    width: 30
                                    height: 30
                                    smooth: true
                                }

                                Text {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: "Eddora"
                                    font.family: Theme.displayFont
                                    font.pixelSize: 27
                                    font.weight: Font.Bold
                                    font.letterSpacing: 0.1
                                    color: Theme.text
                                }

                                Icon {
                                    anchors.verticalCenter: parent.verticalCenter
                                    name: "chevron-down"
                                    size: 13
                                    color: Theme.textMuted
                                }
                            }

                            MouseArea {
                                id: brandMouse
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: {
                                    if (window.brandMenuOpen)
                                        window.brandMenuOpen = false;
                                    else
                                        window.openBrandMenu();
                                }
                            }
                        }

                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: 1
                            height: 22
                            color: Theme.border
                        }

                        Row {
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 6

                            Icon {
                                anchors.verticalCenter: parent.verticalCenter
                                name: "file-text"
                                size: 14
                                color: Theme.textMuted
                            }

                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                width: Math.min(implicitWidth, Math.max(86, window.width * 0.115))
                                text: Doc.fileName
                                elide: Text.ElideMiddle
                                font.family: Theme.proseFont
                                font.pixelSize: 13
                                font.weight: Font.Medium
                                color: Theme.textSecondary
                            }

                            Rectangle {
                                anchors.verticalCenter: parent.verticalCenter
                                visible: Doc.dirty
                                width: 7
                                height: 7
                                radius: 3.5
                                color: Theme.accent
                                opacity: 0.95
                            }
                        }
                    }
                }

                // Center: view mode
                Segmented {
                    Layout.alignment: Qt.AlignVCenter
                    options: [
                        { value: "edit", icon: "square-pen", label: "Write", tooltip: "Editor only  ·  Ctrl+1" },
                        { value: "split", icon: "columns-2", label: "Split", tooltip: "Editor and preview  ·  Ctrl+2" },
                        { value: "preview", icon: "eye", label: "Read", tooltip: "Preview only  ·  Ctrl+3" }
                    ]
                    currentValue: App.viewMode
                    onSelected: function(value) { window.setViewMode(value); }
                }

                // End cluster: direction + theme
                Item {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 120
                    Layout.fillHeight: true

                    Row {
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 6

                        Segmented {
                            compact: true
                            options: [
                                { value: "auto", label: "Auto", tooltip: "Detect direction from the document  ·  Ctrl+Shift+X" },
                                { value: "rtl", label: "RTL", tooltip: "Right-to-left document with Vazirmatn" },
                                { value: "ltr", label: "LTR", tooltip: "Left-to-right document" }
                            ]
                            currentValue: App.directionMode
                            onSelected: function(value) { App.directionMode = value; }
                        }

                        IconButton {
                            buttonSize: 34
                            iconSize: 17
                            radius: 10
                            hoverColor: Theme.surfaceAlt
                            icon: App.dark ? "sun" : "moon"
                            tooltip: App.dark ? "Switch to light theme  ·  Ctrl+Shift+D" : "Switch to dark theme  ·  Ctrl+Shift+D"
                            onClicked: App.toggleTheme()
                        }
                    }
                }
            }
        }

        // Window caption buttons stay on the physical top-right, as on Windows.
        Row {
            id: windowControls
            anchors.top: parent.top
            anchors.topMargin: 4
            anchors.right: parent.right
            z: 100

            WindowButton {
                icon: "minus"
                onClicked: window.showMinimized()
            }
            WindowButton {
                icon: window.visibility === Window.Maximized ? "restore" : "square"
                onClicked: window.toggleMaximize()
            }
            WindowButton {
                icon: "x"
                danger: true
                onClicked: window.close()
            }
        }

        // ===================================================================
        // Toolbar row: file, formatting and history
        // ===================================================================
        Item {
            id: toolbarArea
            x: 0
            y: window.headerHeight
            width: shell.width
            height: window.toolbarHeight
            LayoutMirroring.enabled: Theme.rtl
            LayoutMirroring.childrenInherit: true

            MouseArea {
                anchors.fill: parent
                onPressed: window.startSystemMove()
                onDoubleClicked: window.toggleMaximize()
            }

            Rectangle {
                anchors.centerIn: parent
                width: toolRow.implicitWidth + 14
                height: 40
                radius: 12
                color: Theme.toolbarBg
                border.width: 1
                border.color: Theme.border

                Row {
                    id: toolRow
                    anchors.centerIn: parent
                    spacing: 2

                    IconButton {
                        icon: "file-plus"
                        tooltip: "New document  ·  Ctrl+N"
                        onClicked: window.beginNew()
                    }
                    IconButton {
                        icon: "folder-open"
                        tooltip: "Open file…  ·  Ctrl+O"
                        onClicked: window.beginOpenDialog()
                    }
                    IconButton {
                        icon: "save"
                        iconColor: Doc.dirty ? Theme.accent : Theme.textSecondary
                        tooltip: "Save  ·  Ctrl+S"
                        onClicked: window.saveDocument()
                    }

                    Rectangle {
                        anchors.verticalCenter: parent.verticalCenter
                        width: 1
                        height: 20
                        color: Theme.border
                    }

                    IconButton {
                        icon: "heading-1"
                        enabled: window.formatsEnabled
                        tooltip: "Heading 1"
                        onClicked: window.runFormat("heading1")
                    }
                    IconButton {
                        icon: "heading-2"
                        enabled: window.formatsEnabled
                        tooltip: "Heading 2"
                        onClicked: window.runFormat("heading2")
                    }
                    IconButton {
                        icon: "bold"
                        enabled: window.formatsEnabled
                        tooltip: "Bold  ·  Ctrl+B"
                        onClicked: window.runFormat("bold")
                    }
                    IconButton {
                        icon: "italic"
                        enabled: window.formatsEnabled
                        tooltip: "Italic  ·  Ctrl+I"
                        onClicked: window.runFormat("italic")
                    }
                    IconButton {
                        icon: "strikethrough"
                        enabled: window.formatsEnabled
                        tooltip: "Strikethrough"
                        onClicked: window.runFormat("strike")
                    }
                    IconButton {
                        icon: "code"
                        enabled: window.formatsEnabled
                        tooltip: "Inline code  ·  Ctrl+E"
                        onClicked: window.runFormat("inlineCode")
                    }
                    IconButton {
                        icon: "square-code"
                        enabled: window.formatsEnabled
                        tooltip: "Code block  ·  Ctrl+Shift+E"
                        onClicked: window.runFormat("codeblock")
                    }
                    IconButton {
                        icon: "text-quote"
                        enabled: window.formatsEnabled
                        tooltip: "Quote"
                        onClicked: window.runFormat("quote")
                    }
                    IconButton {
                        icon: "list"
                        enabled: window.formatsEnabled
                        tooltip: "Bulleted list"
                        onClicked: window.runFormat("bullet")
                    }
                    IconButton {
                        icon: "list-ordered"
                        enabled: window.formatsEnabled
                        tooltip: "Numbered list"
                        onClicked: window.runFormat("ordered")
                    }
                    IconButton {
                        icon: "list-todo"
                        enabled: window.formatsEnabled
                        tooltip: "Task list"
                        onClicked: window.runFormat("task")
                    }
                    IconButton {
                        icon: "link"
                        enabled: window.formatsEnabled
                        tooltip: "Link  ·  Ctrl+K"
                        onClicked: window.runFormat("link")
                    }

                    Rectangle {
                        anchors.verticalCenter: parent.verticalCenter
                        width: 1
                        height: 20
                        color: Theme.border
                    }

                    IconButton {
                        icon: "undo-2"
                        enabled: window.formatsEnabled && editorPane.canUndo
                        tooltip: "Undo  ·  Ctrl+Z"
                        onClicked: window.runFormat("undo")
                    }
                    IconButton {
                        icon: "redo-2"
                        enabled: window.formatsEnabled && editorPane.canRedo
                        tooltip: "Redo  ·  Ctrl+Y"
                        onClicked: window.runFormat("redo")
                    }
                }
            }
        }

        // ===================================================================
        // Workspace: editor / preview with a draggable splitter
        // ===================================================================
        Item {
            id: workspaceArea
            x: 0
            y: window.headerHeight + window.toolbarHeight
            width: shell.width
            height: shell.height - window.headerHeight - window.toolbarHeight - window.statusHeight

            Item {
                id: stage
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                anchors.topMargin: 4
                anchors.bottomMargin: 6

                property real splitRatio: 0.46
                readonly property real handleWidth: 16
                readonly property bool split: App.viewMode === "split"
                readonly property real usableWidth: Math.max(1, width - handleWidth)
                readonly property real editorWidth: split ? Math.round(usableWidth * splitRatio) : width
                readonly property real previewWidth: split ? usableWidth - editorWidth : width

                EditorPane {
                    id: editorPane
                    visible: App.viewMode !== "preview"
                    x: stage.split && Theme.rtl ? stage.width - stage.editorWidth : 0
                    y: 0
                    width: stage.editorWidth
                    height: stage.height
                }

                PreviewPane {
                    id: previewPane
                    visible: App.viewMode !== "edit"
                    x: stage.split ? (Theme.rtl ? 0 : stage.editorWidth + stage.handleWidth) : 0
                    y: 0
                    width: stage.previewWidth
                    height: stage.height
                    sourceText: editorPane.editorText
                    baseUrl: Doc.folderUrl
                }

                Item {
                    id: splitHandle
                    visible: stage.split
                    x: Theme.rtl ? stage.previewWidth : stage.editorWidth
                    y: 0
                    width: stage.handleWidth
                    height: stage.height

                    Rectangle {
                        anchors.centerIn: parent
                        width: 4
                        height: 36
                        radius: 2
                        color: handleMouse.pressed ? Theme.accent
                                                    : (handleMouse.containsMouse ? Theme.accentHover : Theme.borderStrong)
                        opacity: handleMouse.containsMouse || handleMouse.pressed ? 0.95 : 0.65
                        Behavior on color { ColorAnimation { duration: 110 } }
                    }

                    MouseArea {
                        id: handleMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.SplitHCursor
                        preventStealing: true
                        onPositionChanged: function(mouse) {
                            if (!pressed)
                                return;
                            const localX = mapToItem(stage, mouse.x, mouse.y).x;
                            let ratio;
                            if (Theme.rtl)
                                ratio = (stage.width - localX - stage.handleWidth / 2) / stage.usableWidth;
                            else
                                ratio = (localX - stage.handleWidth / 2) / stage.usableWidth;
                            stage.splitRatio = Math.max(0.26, Math.min(0.74, ratio));
                        }
                    }
                }
            }
        }

        // ===================================================================
        // Status bar
        // ===================================================================
        Rectangle {
            id: statusBar
            x: 0
            y: shell.height - window.statusHeight
            width: shell.width
            height: window.statusHeight
            color: "transparent"
            LayoutMirroring.enabled: Theme.rtl
            LayoutMirroring.childrenInherit: true

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 22
                anchors.rightMargin: 18
                spacing: 8

                Rectangle {
                    Layout.alignment: Qt.AlignVCenter
                    width: 6
                    height: 6
                    radius: 3
                    color: Doc.dirty ? Theme.accent : (Doc.filePath.length > 0 ? Theme.link : Theme.textMuted)
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    text: Doc.dirty ? "Unsaved changes"
                                   : (Doc.filePath.length > 0 ? "All changes saved" : "Draft · not saved yet")
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    font.weight: Font.Medium
                    color: Doc.dirty ? Theme.textSecondary : Theme.textMuted
                }

                Item { Layout.fillWidth: true }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    visible: App.viewMode !== "preview"
                    text: "Ln " + editorPane.cursorLine + ", Col " + editorPane.cursorColumn
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    color: Theme.textSecondary
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    visible: App.viewMode !== "preview"
                    text: "·"
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    color: Theme.textMuted
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    text: window.formatNumber(Doc.wordCount) + (Doc.wordCount === 1 ? " word" : " words")
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    color: Theme.textSecondary
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    text: "·"
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    color: Theme.textMuted
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    text: window.formatNumber(Doc.charCount) + (Doc.charCount === 1 ? " character" : " characters")
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    color: Theme.textSecondary
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    text: "·"
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    color: Theme.textMuted
                }

                IconButton {
                    Layout.alignment: Qt.AlignVCenter
                    buttonSize: 24
                    iconSize: 13
                    radius: 6
                    icon: "zoom-out"
                    enabled: App.fontSize > 11
                    tooltip: "Smaller text  ·  Ctrl+-"
                    onClicked: App.zoomOut()
                }

                Item {
                    Layout.alignment: Qt.AlignVCenter
                    Layout.preferredWidth: zoomLabel.implicitWidth + 10
                    implicitHeight: 24

                    Text {
                        id: zoomLabel
                        anchors.centerIn: parent
                        text: Math.round(App.fontSize / 15 * 100) + "%"
                        font.family: Theme.proseFont
                        font.pixelSize: 12
                        font.weight: Font.Medium
                        color: Theme.textSecondary
                    }

                    MouseArea {
                        id: zoomMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: App.resetZoom()

                        ToolTip {
                            id: zoomTooltip
                            visible: zoomMouse.containsMouse
                            delay: 550
                            text: "Reset text size  ·  Ctrl+0"
                            font.family: Theme.proseFont
                            font.pixelSize: 12
                            padding: 0
                            background: Rectangle {
                                color: Theme.tooltipBg
                                radius: 7
                                implicitWidth: zoomTipText.implicitWidth + 20
                                implicitHeight: zoomTipText.implicitHeight + 12
                            }
                            contentItem: Text {
                                id: zoomTipText
                                text: zoomTooltip.text
                                color: Theme.tooltipText
                                font: zoomTooltip.font
                            }
                        }
                    }
                }

                IconButton {
                    Layout.alignment: Qt.AlignVCenter
                    buttonSize: 24
                    iconSize: 13
                    radius: 6
                    icon: "zoom-in"
                    enabled: App.fontSize < 24
                    tooltip: "Larger text  ·  Ctrl+="
                    onClicked: App.zoomIn()
                }
            }
        }

        // ===================================================================
        // Toast
        // ===================================================================
        Rectangle {
            id: toast
            z: 800
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: statusBar.top
            anchors.bottomMargin: 16
            width: Math.min(toastContent.implicitWidth + 32, shell.width - 80)
            height: 40
            radius: 11
            color: Theme.toastBg
            opacity: 0
            visible: opacity > 0
            Behavior on opacity { NumberAnimation { duration: 170 } }

            Row {
                id: toastContent
                anchors.centerIn: parent
                spacing: 8

                Icon {
                    anchors.verticalCenter: parent.verticalCenter
                    name: window.toastIsError ? "circle-alert" : "info"
                    size: 15
                    color: window.toastIsError ? "#FF8A80" : Theme.alpha(Theme.toastText, 0.85)
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: window.toastMessage
                    elide: Text.ElideMiddle
                    width: Math.min(implicitWidth, shell.width - 160)
                    font.family: Theme.proseFont
                    font.pixelSize: 13
                    font.weight: Font.Medium
                    color: Theme.toastText
                }
            }

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    toast.opacity = 0;
                    toastTimer.stop();
                }
            }
        }

        Timer {
            id: toastTimer
            interval: 2400
            onTriggered: toast.opacity = 0
        }

        // ===================================================================
        // Title-bar menu (brand button)
        // ===================================================================
        Item {
            id: brandMenuLayer
            anchors.fill: parent
            visible: window.brandMenuOpen
            z: 900
            opacity: visible ? 1.0 : 0.0
            Behavior on opacity { NumberAnimation { duration: 110 } }

            MouseArea {
                anchors.fill: parent
                onClicked: window.brandMenuOpen = false
            }

            Rectangle {
                id: brandMenuPanel
                x: window.brandMenuX
                y: window.brandMenuY
                width: window.brandMenuWidth
                height: Math.min(menuFlick.contentHeight + 16, shell.height - window.brandMenuY - 20)
                radius: 13
                color: Theme.surface
                border.width: 1
                border.color: Theme.border
                clip: true
                LayoutMirroring.enabled: Theme.rtl
                LayoutMirroring.childrenInherit: true

                Flickable {
                    id: menuFlick
                    anchors.fill: parent
                    anchors.margins: 8
                    contentWidth: width
                    contentHeight: menuColumn.height
                    boundsBehavior: Flickable.StopAtBounds
                    flickableDirection: Flickable.VerticalFlick
                    interactive: contentHeight > height
                    ScrollBar.vertical: AppScrollBar {
                        policy: ScrollBar.AsNeeded
                    }

                    Column {
                        id: menuColumn
                        width: menuFlick.width
                        spacing: 2

                        Text {
                            width: parent.width
                            leftPadding: Theme.rtl ? 0 : 10
                            rightPadding: Theme.rtl ? 10 : 0
                            topPadding: 6
                            bottomPadding: 4
                            text: "DOCUMENT"
                            horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                            LayoutMirroring.enabled: false
                            font.family: Theme.proseFont
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1.3
                            color: Theme.textMuted
                        }

                        MenuRow {
                            icon: "file-plus"
                            title: "New document"
                            shortcut: "Ctrl+N"
                            onClicked: window.beginNew()
                        }
                        MenuRow {
                            icon: "folder-open"
                            title: "Open file…"
                            shortcut: "Ctrl+O"
                            onClicked: window.beginOpenDialog()
                        }
                        MenuRow {
                            icon: "save"
                            title: "Save"
                            shortcut: "Ctrl+S"
                            onClicked: {
                                window.brandMenuOpen = false;
                                window.saveDocument();
                            }
                        }
                        MenuRow {
                            icon: "copy"
                            title: "Save as…"
                            shortcut: "Ctrl+Shift+S"
                            onClicked: {
                                window.brandMenuOpen = false;
                                window.saveAsDocument();
                            }
                        }

                        Item {
                            width: parent.width
                            height: 13
                            Rectangle {
                                anchors.verticalCenter: parent.verticalCenter
                                x: 6
                                width: parent.width - 12
                                height: 1
                                color: Theme.border
                            }
                        }

                        Text {
                            width: parent.width
                            leftPadding: Theme.rtl ? 0 : 10
                            rightPadding: Theme.rtl ? 10 : 0
                            topPadding: 2
                            bottomPadding: 4
                            text: "SAMPLES"
                            horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                            LayoutMirroring.enabled: false
                            font.family: Theme.proseFont
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1.3
                            color: Theme.textMuted
                        }

                        MenuRow {
                            icon: "languages"
                            title: "Arabic sample"
                            subtitle: "مستند عربي من اليمين إلى اليسار بخط Vazirmatn"
                            onClicked: window.loadSample("ar")
                        }
                        MenuRow {
                            icon: "file-text"
                            title: "English sample"
                            subtitle: "Left-to-right starter document"
                            onClicked: window.loadSample("en")
                        }

                        Item {
                            visible: Doc.recentFiles.length > 0
                            width: parent.width
                            height: 13
                            Rectangle {
                                anchors.verticalCenter: parent.verticalCenter
                                x: 6
                                width: parent.width - 12
                                height: 1
                                color: Theme.border
                            }
                        }

                        RowLayout {
                            visible: Doc.recentFiles.length > 0
                            width: parent.width
                            height: 30

                            Text {
                                Layout.leftMargin: 10
                                Layout.rightMargin: 8
                                Layout.fillWidth: true
                                text: "RECENT"
                                horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 10
                                font.weight: Font.DemiBold
                                font.letterSpacing: 1.3
                                color: Theme.textMuted
                            }

                            IconButton {
                                buttonSize: 26
                                iconSize: 13
                                radius: 7
                                icon: "trash-2"
                                tooltip: "Clear recent files"
                                onClicked: Doc.clearRecent()
                            }
                        }

                        Repeater {
                            model: Doc.recentFiles.slice(0, 5)
                            delegate: Rectangle {
                                id: recentRow
                                required property var modelData
                                required property int index
                                width: menuColumn.width
                                height: 46
                                radius: 8
                                color: recentMouse.containsMouse ? Theme.hover : "transparent"

                                MouseArea {
                                    id: recentMouse
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: window.loadRecent(recentRow.modelData)
                                }

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 10
                                    anchors.rightMargin: 4
                                    spacing: 9

                                    Icon {
                                        Layout.alignment: Qt.AlignVCenter
                                        name: "file-text"
                                        size: 15
                                        color: Theme.textSecondary
                                    }

                                    Column {
                                        Layout.fillWidth: true
                                        Layout.alignment: Qt.AlignVCenter
                                        spacing: 1

                                        Text {
                                            width: parent.width
                                            text: window.fileNameOf(recentRow.modelData)
                                            elide: Text.ElideRight
                                            horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                            LayoutMirroring.enabled: false
                                            font.family: Theme.proseFont
                                            font.pixelSize: 13
                                            font.weight: Font.Medium
                                            color: Theme.text
                                        }

                                        Text {
                                            width: parent.width
                                            text: window.folderOf(recentRow.modelData)
                                            elide: Text.ElideMiddle
                                            horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                            LayoutMirroring.enabled: false
                                            font.family: Theme.proseFont
                                            font.pixelSize: 11
                                            color: Theme.textMuted
                                        }
                                    }

                                    IconButton {
                                        Layout.alignment: Qt.AlignVCenter
                                        buttonSize: 28
                                        iconSize: 14
                                        radius: 7
                                        icon: "x"
                                        tooltip: "Remove from recent"
                                        onClicked: Doc.removeRecent(recentRow.modelData)
                                    }
                                }
                            }
                        }

                        Item {
                            width: parent.width
                            height: 13
                            Rectangle {
                                anchors.verticalCenter: parent.verticalCenter
                                x: 6
                                width: parent.width - 12
                                height: 1
                                color: Theme.border
                            }
                        }

                        MenuRow {
                            icon: "info"
                            title: "About Eddora"
                            shortcut: "v" + Qt.application.version
                            onClicked: {
                                window.brandMenuOpen = false;
                                window.aboutOpen = true;
                            }
                        }

                        MenuRow {
                            icon: Theme.dark ? "sun" : "moon"
                            title: App.dark ? "Switch to light theme" : "Switch to dark theme"
                            shortcut: "Ctrl+Shift+D"
                            onClicked: {
                                window.brandMenuOpen = false;
                                App.toggleTheme();
                            }
                        }
                    }
                }
            }
        }

        // ===================================================================
        // About dialog
        // ===================================================================
        Item {
            id: aboutLayer
            anchors.fill: parent
            visible: window.aboutOpen
            z: 1000

            Rectangle {
                anchors.fill: parent
                color: Theme.overlay

                MouseArea {
                    anchors.fill: parent
                    onClicked: window.closeOverlays()
                }
            }

            Rectangle {
                anchors.centerIn: parent
                width: Math.min(460, shell.width - 48)
                height: aboutColumn.implicitHeight + 52
                radius: 18
                color: Theme.surface
                border.width: 1
                border.color: Theme.border
                LayoutMirroring.enabled: Theme.rtl
                LayoutMirroring.childrenInherit: true

                Column {
                    id: aboutColumn
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 26
                    spacing: 14

                    RowLayout {
                        width: parent.width
                        spacing: 14

                        Image {
                            Layout.alignment: Qt.AlignVCenter
                            source: Theme.dark ? "qrc:/icons/eddora-icon-light.svg"
                                               : "qrc:/icons/eddora-icon-dark.svg"
                            sourceSize.width: 112
                            sourceSize.height: 112
                            width: 56
                            height: 56
                            smooth: true
                        }

                        Column {
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignVCenter
                            spacing: 1

                            Text {
                                width: parent.width
                                text: "Eddora"
                                horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.displayFont
                                font.pixelSize: 34
                                font.weight: Font.Bold
                                color: Theme.heading
                            }

                            Text {
                                width: parent.width
                                text: "WRITE • ORGANIZE • EXPLORE"
                                horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 9
                                font.weight: Font.DemiBold
                                font.letterSpacing: 1.6
                                color: Theme.gold
                            }

                            Text {
                                width: parent.width
                                text: "Version " + Qt.application.version
                                horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 11
                                color: Theme.textMuted
                            }
                        }
                    }

                    Rectangle {
                        x: Theme.rtl ? aboutColumn.width - width : 0
                        width: 44
                        height: 3
                        radius: 1.5
                        color: Theme.gold
                    }

                    Text {
                        width: parent.width
                        text: "A calm Markdown editor shaped by Nordic clarity: ivory paper, deep blue ink and rune-gold details. Write Arabic or Persian from right to left while code blocks stay firmly left-to-right."
                        wrapMode: Text.Wrap
                        horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 14
                        color: Theme.textSecondary
                        lineHeight: 1.08
                    }

                    Flow {
                        width: parent.width
                        spacing: 7

                        Repeater {
                            model: ["RTL-aware layout", "Vazirmatn", "Cormorant Garamond", "JetBrains Mono", "Nordic palette", "Live preview"]
                            delegate: Rectangle {
                                required property var modelData
                                width: chipText.implicitWidth + 18
                                height: 26
                                radius: 8
                                color: Theme.surfaceAlt
                                border.width: 1
                                border.color: Theme.border

                                Text {
                                    id: chipText
                                    anchors.centerIn: parent
                                    text: modelData
                                    font.family: Theme.proseFont
                                    font.pixelSize: 12
                                    font.weight: Font.Medium
                                    color: Theme.textSecondary
                                }
                            }
                        }
                    }

                    Text {
                        width: parent.width
                        text: "Icons by Lucide (ISC). Vazirmatn, Cormorant Garamond and JetBrains Mono are bundled under the SIL Open Font License."
                        wrapMode: Text.Wrap
                        horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 11
                        color: Theme.textMuted
                        lineHeight: 1.05
                    }

                    Rectangle {
                        width: parent.width
                        height: 1
                        color: Theme.border
                    }

                    Item {
                        id: mimoraFooter
                        width: parent.width
                        height: mimoraFooterRow.implicitHeight

                        RowLayout {
                            id: mimoraFooterRow
                            anchors.fill: parent
                            spacing: 12

                            Column {
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignVCenter
                                spacing: 1

                                Text {
                                    width: parent.width
                                    text: "© 2026 Mimora Team"
                                    horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                    LayoutMirroring.enabled: false
                                    font.family: Theme.proseFont
                                    font.pixelSize: 12
                                    font.weight: Font.DemiBold
                                    color: mimoraFooterMouse.containsMouse ? Theme.gold : Theme.textSecondary
                                    Behavior on color { ColorAnimation { duration: 110 } }
                                }

                                Text {
                                    width: parent.width
                                    text: "A Mimora product · Wisdom meets engineering"
                                    horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                    LayoutMirroring.enabled: false
                                    font.family: Theme.proseFont
                                    font.pixelSize: 11
                                    color: Theme.textMuted
                                }
                            }

                            Item {
                                Layout.alignment: Qt.AlignVCenter
                                Layout.preferredWidth: 116
                                Layout.preferredHeight: 16

                                Image {
                                    anchors.fill: parent
                                    source: Theme.dark ? "qrc:/icons/mimora-wordmark-dark.png"
                                                       : "qrc:/icons/mimora-wordmark-light.png"
                                    sourceSize.width: 320
                                    sourceSize.height: 44
                                    fillMode: Image.PreserveAspectFit
                                    smooth: true
                                }
                            }
                        }

                        MouseArea {
                            id: mimoraFooterMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: App.openUrl("https://mimora.dev")

                            ToolTip {
                                id: mimoraTip
                                visible: mimoraFooterMouse.containsMouse
                                delay: 500
                                text: "Mimora — Wisdom meets engineering"
                                font.family: Theme.proseFont
                                font.pixelSize: 12
                                padding: 0
                                background: Rectangle {
                                    color: Theme.tooltipBg
                                    radius: 7
                                    implicitWidth: mimoraTipLabel.implicitWidth + 20
                                    implicitHeight: mimoraTipLabel.implicitHeight + 12
                                }
                                contentItem: Text {
                                    id: mimoraTipLabel
                                    text: mimoraTip.text
                                    color: Theme.tooltipText
                                    font: mimoraTip.font
                                }
                            }
                        }
                    }

                    RowLayout {
                        width: parent.width
                        spacing: 8

                        Item { Layout.fillWidth: true }

                        AppButton {
                            label: "Close"
                            variant: "primary"
                            onClicked: window.closeOverlays()
                        }
                    }
                }
            }
        }

        // ===================================================================
        // Unsaved changes dialog
        // ===================================================================
        Item {
            id: confirmLayer
            anchors.fill: parent
            visible: window.confirmOpen
            z: 1100

            Rectangle {
                anchors.fill: parent
                color: Theme.overlay

                MouseArea {
                    anchors.fill: parent
                    onClicked: window.cancelConfirm()
                }
            }

            Rectangle {
                anchors.centerIn: parent
                width: Math.min(450, shell.width - 48)
                height: confirmColumn.implicitHeight + 52
                radius: 18
                color: Theme.surface
                border.width: 1
                border.color: Theme.border
                LayoutMirroring.enabled: Theme.rtl
                LayoutMirroring.childrenInherit: true

                Column {
                    id: confirmColumn
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 26
                    spacing: 14

                    Row {
                        width: parent.width
                        spacing: 12

                        Rectangle {
                            width: 42
                            height: 42
                            radius: 12
                            color: Theme.accentSoft
                            border.width: 1
                            border.color: Theme.accentBorder

                            Icon {
                                anchors.centerIn: parent
                                name: "circle-alert"
                                size: 20
                                color: Theme.accent
                            }
                        }

                        Column {
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 2
                            width: parent.width - 54

                            Text {
                                width: parent.width
                                text: "Save your changes?"
                                wrapMode: Text.Wrap
                                horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 17
                                font.weight: Font.DemiBold
                                color: Theme.text
                            }

                            Text {
                                width: parent.width
                                text: Doc.fileName
                                elide: Text.ElideMiddle
                                horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 13
                                color: Theme.textMuted
                            }
                        }
                    }

                    Text {
                        width: parent.width
                        text: "Your edits to this document haven't been saved yet. If you continue without saving, they will be lost."
                        wrapMode: Text.Wrap
                        horizontalAlignment: Theme.rtl ? Text.AlignRight : Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 14
                        color: Theme.textSecondary
                        lineHeight: 1.08
                    }

                    RowLayout {
                        width: parent.width
                        spacing: 8

                        Item { Layout.fillWidth: true }

                        AppButton {
                            label: "Cancel"
                            variant: "ghost"
                            onClicked: window.cancelConfirm()
                        }
                        AppButton {
                            label: "Don't save"
                            variant: "danger"
                            onClicked: window.confirmDiscard()
                        }
                        AppButton {
                            label: "Save"
                            icon: "save"
                            variant: "primary"
                            onClicked: window.confirmSave()
                        }
                    }
                }
            }
        }

        // ===================================================================
        // File drop target
        // ===================================================================
        DropArea {
            anchors.fill: parent
            z: 3000
            onDropped: function(drop) {
                if (drop.hasUrls && drop.urls.length > 0) {
                    drop.accept(Qt.CopyAction);
                    const url = drop.urls[0];
                    window.guardUnsaved(function() {
                        if (Doc.loadFile(url))
                            window.afterDocumentLoaded();
                    });
                }
            }
        }

        // ===================================================================
        // Frameless window resize handles
        // ===================================================================
        MouseArea {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 5
            z: 2500
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeVerCursor
            onPressed: window.startSystemResize(Qt.TopEdge)
        }
        MouseArea {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 5
            z: 2500
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeVerCursor
            onPressed: window.startSystemResize(Qt.BottomEdge)
        }
        MouseArea {
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 5
            z: 2500
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeHorCursor
            onPressed: window.startSystemResize(Qt.LeftEdge)
        }
        MouseArea {
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 5
            z: 2500
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeHorCursor
            onPressed: window.startSystemResize(Qt.RightEdge)
        }
        MouseArea {
            anchors.left: parent.left
            anchors.top: parent.top
            width: 10
            height: 10
            z: 2600
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeFDiagCursor
            onPressed: window.startSystemResize(Qt.LeftEdge | Qt.TopEdge)
        }
        MouseArea {
            anchors.right: parent.right
            anchors.top: parent.top
            width: 10
            height: 10
            z: 2600
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeBDiagCursor
            onPressed: window.startSystemResize(Qt.RightEdge | Qt.TopEdge)
        }
        MouseArea {
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            width: 10
            height: 10
            z: 2600
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeBDiagCursor
            onPressed: window.startSystemResize(Qt.LeftEdge | Qt.BottomEdge)
        }
        MouseArea {
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            width: 10
            height: 10
            z: 2600
            enabled: window.visibility !== Window.Maximized
            cursorShape: Qt.SizeFDiagCursor
            onPressed: window.startSystemResize(Qt.RightEdge | Qt.BottomEdge)
        }
    }
}
