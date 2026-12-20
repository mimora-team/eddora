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
    readonly property int tabBarHeight: 42
    readonly property int statusHeight: 34
    readonly property int windowControlsWidth: 132
    readonly property int brandMenuWidth: 316
    readonly property string discussionsUrl: "https://github.com/mimora-team/eddora/discussions"
    readonly property string bugReportUrl: "https://github.com/mimora-team/eddora/issues/new?template=bug_report.yml"
    readonly property string featureRequestUrl: "https://github.com/mimora-team/eddora/issues/new?template=feature_request.yml"
    readonly property bool formatsEnabled: App.viewMode !== "preview"
    readonly property bool overlayOpen: confirmOpen || aboutOpen || shortcutsOpen
    readonly property bool modalBlocking: overlayOpen || brandMenuOpen

    property bool forceClose: false
    property bool brandMenuOpen: false
    property real brandMenuX: 20
    property real brandMenuY: 64
    property bool confirmOpen: false
    property bool closingWindow: false
    property var pendingAction: null
    property var pendingAfterSave: null
    property bool aboutOpen: false
    property bool shortcutsOpen: false
    property string toastMessage: ""
    property bool toastIsError: false
    property bool windowStateReady: false
    property real normalWidth: 1360
    property real normalHeight: 860

    // -----------------------------------------------------------------------
    // Window and document helpers
    // -----------------------------------------------------------------------

    function toggleMaximize() {
        if (window.visibility === Window.Maximized) {
            window.showNormal();
        } else {
            if (window.visibility === Window.Windowed) {
                normalWidth = window.width;
                normalHeight = window.height;
            }
            window.showMaximized();
        }
    }

    function restoreWindowState() {
        const s = window.screen;
        const state = App.windowState();
        let targetWidth = window.width;
        let targetHeight = window.height;
        if (state.width >= window.minimumWidth && state.height >= window.minimumHeight) {
            targetWidth = state.width;
            targetHeight = state.height;
        }
        if (s && s.desktopAvailableWidth > 0) {
            targetWidth = Math.max(window.minimumWidth, Math.min(targetWidth, s.desktopAvailableWidth - 48));
            targetHeight = Math.max(window.minimumHeight, Math.min(targetHeight, s.desktopAvailableHeight - 72));
        }
        window.width = targetWidth;
        window.height = targetHeight;
        if (s && s.desktopAvailableWidth > 0) {
            window.x = s.virtualX + Math.round((s.desktopAvailableWidth - targetWidth) / 2);
            window.y = s.virtualY + Math.round((s.desktopAvailableHeight - targetHeight) / 2);
        }
        normalWidth = targetWidth;
        normalHeight = targetHeight;
        if (state.maximized) {
            Qt.callLater(function() {
                if (window.visibility !== Window.Maximized)
                    window.showMaximized();
            });
        }
    }

    function scheduleWindowStateSave() {
        if (windowStateReady)
            windowStateTimer.restart();
    }

    function saveWindowStateNow() {
        if (!windowStateReady)
            return;
        const maximized = window.visibility === Window.Maximized;
        const useNormal = window.visibility !== Window.Windowed;
        const width = Math.round(useNormal ? normalWidth : window.width);
        const height = Math.round(useNormal ? normalHeight : window.height);
        App.saveWindowState(width, height, maximized);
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
        } else {
            editorPane.releaseFocus();
        }
    }

    function cycleEditorDirection() {
        const cycle = function(current) {
            if (current === "auto")
                return "rtl";
            if (current === "rtl")
                return "ltr";
            return "auto";
        };
        App.editorDirectionMode = cycle(App.editorDirectionMode);
    }

    function runFormat(command) {
        if (!formatsEnabled)
            return;
        editorPane.applyCommand(command);
    }

    function toggleTaskLine(lineNumber) {
        editorPane.toggleTaskLine(lineNumber);
    }

    function openBrandMenu() {
        const p = brandButton.mapToItem(shell, 0, 0);
        let targetX = Math.max(12, Math.min(p.x, shell.width - brandMenuWidth - 12));
        brandMenuX = targetX;
        brandMenuY = p.y + brandButton.height + 8;
        brandMenuOpen = true;
    }

    function openShortcuts() {
        brandMenuOpen = false;
        shortcutsOpen = true;
    }

    function closeOverlays() {
        if (confirmOpen) {
            confirmOpen = false;
            closingWindow = false;
            pendingAction = null;
            pendingAfterSave = null;
        }
        aboutOpen = false;
        shortcutsOpen = false;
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
        closingWindow = false;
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
        if (window.closingWindow && Doc.dirty)
            Doc.discardChanges();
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

    function exportName(url) {
        try {
            return decodeURIComponent(String(url).replace(/^file:\/\//i, "").split(/[\\/]/).pop());
        } catch (error) {
            return "";
        }
    }

    function exportDocument(format, url) {
        const ok = format === "pdf"
                ? Exporter.exportPdf(Doc.text, Doc.folderUrl, url, Theme.htmlPalette)
                : Exporter.exportHtml(Doc.text, Doc.folderUrl, url, Theme.htmlPalette);
        if (ok)
            showToast("Exported " + exportName(url));
    }

    function beginExportHtml() {
        brandMenuOpen = false;
        exportHtmlDialog.selectedFile = Doc.suggestedExportUrl("html");
        exportHtmlDialog.open();
    }

    function beginExportPdf() {
        brandMenuOpen = false;
        exportPdfDialog.selectedFile = Doc.suggestedExportUrl("pdf");
        exportPdfDialog.open();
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
        Doc.newTab();
        afterDocumentLoaded();
    }

    function selectTab(index) {
        brandMenuOpen = false;
        if (index === Doc.currentTab)
            return;
        Doc.selectTab(index);
        afterDocumentLoaded();
    }

    function requestCloseTab(index) {
        const tabs = Doc.tabs;
        if (index < 0 || index >= tabs.length)
            return;
        const closingActive = index === Doc.currentTab;
        if (tabs[index].dirty) {
            if (!closingActive) {
                Doc.selectTab(index);
                afterDocumentLoaded();
            }
            guardUnsaved(function() {
                Doc.closeTab(index);
                window.afterDocumentLoaded();
            });
            return;
        }
        Doc.closeTab(index);
        if (closingActive)
            afterDocumentLoaded();
    }

    function beginWindowClose() {
        closingWindow = true;
        const tabs = Doc.tabs;
        for (let i = 0; i < tabs.length; ++i) {
            if (tabs[i].dirty) {
                if (Doc.currentTab !== i)
                    Doc.selectTab(i);
                guardUnsaved(function() { window.beginWindowClose(); });
                return;
            }
        }
        closingWindow = false;
        forceClose = true;
        window.close();
    }

    function beginOpenDialog() {
        brandMenuOpen = false;
        openDialog.open();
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
        if (Doc.openFilePath(path))
            afterDocumentLoaded();
    }

    onWidthChanged: {
        if (windowStateReady && window.visibility === Window.Windowed)
            normalWidth = window.width;
        scheduleWindowStateSave();
    }

    onHeightChanged: {
        if (windowStateReady && window.visibility === Window.Windowed)
            normalHeight = window.height;
        scheduleWindowStateSave();
    }

    onVisibilityChanged: {
        if (windowStateReady && window.visibility === Window.Windowed) {
            normalWidth = window.width;
            normalHeight = window.height;
        }
        scheduleWindowStateSave();
    }

    onClosing: function(close) {
        saveWindowStateNow();
        if (!forceClose && Doc.dirtyTabCount > 0) {
            close.accepted = false;
            beginWindowClose();
        }
    }

    Component.onCompleted: {
        restoreWindowState();
        windowStateReady = true;
        // Attach the highlighter and direction bridge before loading the
        // document so the initial text is styled in a single pass.
        editorPane.prepare();
        editorPane.loadText(Doc.text);
        Qt.callLater(function() {
            previewPane.scrollToTop();
            if (App.viewMode !== "preview")
                editorPane.focusEditor();
        });
    }

    Timer {
        id: windowStateTimer
        interval: 350
        repeat: false
        onTriggered: window.saveWindowStateNow()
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
        target: Exporter
        function onErrorOccurred(message) {
            window.showToast(message, true);
        }
    }

    Connections {
        target: App
        function onNotifyRequested(message) {
            window.showToast(message, false);
        }
        function onSyncScrollChanged() {
            if (App.syncScroll && App.viewMode === "split")
                previewPane.setScrollRatio(editorPane.scrollRatio());
        }
    }

    Connections {
        target: editorPane
        function onUserScrolled() {
            if (App.syncScroll)
                previewPane.setScrollRatio(editorPane.scrollRatio());
        }
    }

    Connections {
        target: previewPane
        function onUserScrolled() {
            if (App.syncScroll)
                editorPane.setScrollRatio(previewPane.scrollRatio());
        }
    }

    // -----------------------------------------------------------------------
    // Shortcuts
    // -----------------------------------------------------------------------

    Shortcut { sequence: StandardKey.New; enabled: !window.modalBlocking; onActivated: window.beginNew() }
    Shortcut { sequence: StandardKey.Open; enabled: !window.modalBlocking; onActivated: window.beginOpenDialog() }
    Shortcut { sequence: "Ctrl+W"; enabled: !window.modalBlocking; onActivated: window.requestCloseTab(Doc.currentTab) }
    Shortcut { sequence: "Ctrl+Tab"; enabled: !window.modalBlocking; onActivated: window.selectTab((Doc.currentTab + 1) % Math.max(1, Doc.tabCount)) }
    Shortcut { sequence: "Ctrl+Shift+Tab"; enabled: !window.modalBlocking; onActivated: window.selectTab((Doc.currentTab + Math.max(1, Doc.tabCount) - 1) % Math.max(1, Doc.tabCount)) }
    Shortcut { sequence: StandardKey.Save; enabled: !window.modalBlocking; onActivated: window.saveDocument() }
    Shortcut { sequence: StandardKey.SaveAs; enabled: !window.modalBlocking; onActivated: window.saveAsDocument() }
    Shortcut { sequence: "Ctrl+Shift+H"; enabled: !window.modalBlocking; onActivated: window.beginExportHtml() }
    Shortcut { sequence: "Ctrl+Shift+P"; enabled: !window.modalBlocking; onActivated: window.beginExportPdf() }
    Shortcut { sequence: StandardKey.Quit; enabled: !window.modalBlocking; onActivated: window.close() }

    Shortcut { sequence: "Ctrl+B"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("bold") }
    Shortcut { sequence: "Ctrl+I"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("italic") }
    Shortcut { sequence: "Ctrl+K"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("link") }
    Shortcut { sequence: "Ctrl+E"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("inlineCode") }
    Shortcut { sequence: "Ctrl+Shift+E"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("codeblock") }
    Shortcut { sequence: StandardKey.Find; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: editorPane.openFind(false) }
    Shortcut { sequence: "Ctrl+H"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: editorPane.openFind(true) }
    Shortcut { sequence: "F3"; enabled: window.formatsEnabled && !window.modalBlocking && editorPane.findOpen; onActivated: editorPane.findNext() }
    Shortcut { sequence: "Shift+F3"; enabled: window.formatsEnabled && !window.modalBlocking && editorPane.findOpen; onActivated: editorPane.findPrevious() }

    Shortcut { sequence: "Ctrl+Shift+X"; enabled: !window.modalBlocking; onActivated: window.cycleEditorDirection() }
    Shortcut { sequence: "Ctrl+Shift+D"; enabled: !window.modalBlocking; onActivated: App.toggleTheme() }
    Shortcut { sequence: "Ctrl+1"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("heading1") }
    Shortcut { sequence: "Ctrl+2"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("heading2") }
    Shortcut { sequence: "Ctrl+3"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("heading3") }
    Shortcut { sequence: "Ctrl+4"; enabled: window.formatsEnabled && !window.modalBlocking; onActivated: window.runFormat("heading4") }
    Shortcut { sequence: "Ctrl+Shift+1"; enabled: !window.modalBlocking; onActivated: window.setViewMode("edit") }
    Shortcut { sequence: "Ctrl+Shift+2"; enabled: !window.modalBlocking; onActivated: window.setViewMode("split") }
    Shortcut { sequence: "Ctrl+Shift+3"; enabled: !window.modalBlocking; onActivated: window.setViewMode("preview") }
    Shortcut { sequence: "Ctrl+="; enabled: !window.modalBlocking; onActivated: App.zoomIn() }
    Shortcut { sequence: "Ctrl+-"; enabled: !window.modalBlocking; onActivated: App.zoomOut() }
    Shortcut { sequence: "Ctrl+0"; enabled: !window.modalBlocking; onActivated: App.resetZoom() }
    Shortcut { sequence: "F1"; enabled: !window.modalBlocking; onActivated: window.openShortcuts() }
    Shortcut { sequence: "Ctrl+/"; enabled: !window.modalBlocking; onActivated: window.openShortcuts() }
    Shortcut { sequence: "Escape"; enabled: window.brandMenuOpen || window.overlayOpen; onActivated: window.closeOverlays() }
    Shortcut { sequence: "Escape"; enabled: editorPane.findOpen && !window.brandMenuOpen && !window.overlayOpen; onActivated: editorPane.closeFind() }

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
            if (Doc.openFile(selectedFile))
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
        onRejected: {
            window.pendingAfterSave = null;
            window.closingWindow = false;
        }
    }

    FileDialog {
        id: exportHtmlDialog
        title: "Export as HTML"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "html"
        nameFilters: ["HTML files (*.html)"]
        currentFolder: Doc.folderUrl
        onAccepted: window.exportDocument("html", selectedFile)
    }

    FileDialog {
        id: exportPdfDialog
        title: "Export as PDF"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "pdf"
        nameFilters: ["PDF files (*.pdf)"]
        currentFolder: Doc.folderUrl
        onAccepted: window.exportDocument("pdf", selectedFile)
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
        // Header row: brand, document, view mode, theme, captions
        // ===================================================================
        Item {
            id: headerRow
            x: 0
            y: 0
            width: shell.width - window.windowControlsWidth
            height: window.headerHeight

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
                        { value: "edit", icon: "square-pen", label: "Write", tooltip: "Editor only  ·  Ctrl+Shift+1" },
                        { value: "split", icon: "columns-2", label: "Split", tooltip: "Editor and preview  ·  Ctrl+Shift+2" },
                        { value: "preview", icon: "eye", label: "Read", tooltip: "Preview only  ·  Ctrl+Shift+3" }
                    ]
                    currentValue: App.viewMode
                    onSelected: function(value) { window.setViewMode(value); }
                }

                // End cluster: theme
                Item {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 120
                    Layout.fillHeight: true

                    Row {
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 6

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
                        tooltip: "New tab  ·  Ctrl+N"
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
                        tooltip: "Heading 1  ·  Ctrl+1"
                        onClicked: window.runFormat("heading1")
                    }
                    IconButton {
                        icon: "heading-2"
                        enabled: window.formatsEnabled
                        tooltip: "Heading 2  ·  Ctrl+2"
                        onClicked: window.runFormat("heading2")
                    }
                    IconButton {
                        icon: "heading-3"
                        enabled: window.formatsEnabled
                        tooltip: "Heading 3  ·  Ctrl+3"
                        onClicked: window.runFormat("heading3")
                    }
                    IconButton {
                        icon: "heading-4"
                        enabled: window.formatsEnabled
                        tooltip: "Heading 4  ·  Ctrl+4"
                        onClicked: window.runFormat("heading4")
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
                    IconButton {
                        icon: "table"
                        enabled: window.formatsEnabled
                        tooltip: "Insert table"
                        onClicked: window.runFormat("table")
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
        // Workspace: document tabs, editor / preview with a draggable splitter
        // ===================================================================
        DocumentTabs {
            id: documentTabs
            x: 12
            y: window.headerHeight + window.toolbarHeight
            width: shell.width - 24
            height: window.tabBarHeight
            onTabSelected: function(index) { window.selectTab(index) }
            onTabCloseRequested: function(index) { window.requestCloseTab(index) }
            onNewTabRequested: window.beginNew()
        }

        Item {
            id: workspaceArea
            x: 0
            y: window.headerHeight + window.toolbarHeight + window.tabBarHeight
            width: shell.width
            height: shell.height - window.headerHeight - window.toolbarHeight - window.tabBarHeight - window.statusHeight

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
                    x: 0
                    y: 0
                    width: stage.editorWidth
                    height: stage.height
                }

                PreviewPane {
                    id: previewPane
                    visible: App.viewMode !== "edit"
                    x: stage.split ? stage.editorWidth + stage.handleWidth : 0
                    y: 0
                    width: stage.previewWidth
                    height: stage.height
                    sourceText: editorPane.editorText
                    baseUrl: Doc.folderUrl
                }

                Item {
                    id: splitHandle
                    visible: stage.split
                    x: stage.editorWidth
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
                            const ratio = (localX - stage.handleWidth / 2) / stage.usableWidth;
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
                    id: zoomControl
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
                    }

                    AppToolTip {
                        anchorItem: zoomControl
                        hovered: zoomMouse.containsMouse
                        text: "Reset text size  ·  Ctrl+0"
                        delay: 550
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
                            leftPadding: 10
                            rightPadding: 0
                            topPadding: 6
                            bottomPadding: 4
                            text: "DOCUMENT"
                            horizontalAlignment: Text.AlignLeft
                            font.family: Theme.proseFont
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1.3
                            color: Theme.textMuted
                        }

                        MenuRow {
                            icon: "file-plus"
                            title: "New tab"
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
                        MenuRow {
                            icon: "x"
                            title: "Close tab"
                            shortcut: "Ctrl+W"
                            onClicked: {
                                window.brandMenuOpen = false;
                                window.requestCloseTab(Doc.currentTab);
                            }
                        }

                        MenuRow {
                            icon: "search"
                            title: "Find and replace…"
                            shortcut: "Ctrl+F"
                            onClicked: {
                                window.brandMenuOpen = false;
                                if (App.viewMode === "preview")
                                    window.setViewMode("split");
                                editorPane.openFind(false);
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
                            leftPadding: 10
                            rightPadding: 0
                            topPadding: 6
                            bottomPadding: 4
                            text: "EXPORT"
                            horizontalAlignment: Text.AlignLeft
                            font.family: Theme.proseFont
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1.3
                            color: Theme.textMuted
                        }

                        MenuRow {
                            icon: "file-code"
                            title: "Export as HTML…"
                            shortcut: "Ctrl+Shift+H"
                            onClicked: window.beginExportHtml()
                        }
                        MenuRow {
                            icon: "file-text"
                            title: "Export as PDF…"
                            shortcut: "Ctrl+Shift+P"
                            onClicked: window.beginExportPdf()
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
                                horizontalAlignment: Text.AlignLeft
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
                                            horizontalAlignment: Text.AlignLeft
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
                                            horizontalAlignment: Text.AlignLeft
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

                        Text {
                            width: parent.width
                            leftPadding: 10
                            rightPadding: 0
                            topPadding: 6
                            bottomPadding: 4
                            text: "COMMUNITY"
                            horizontalAlignment: Text.AlignLeft
                            font.family: Theme.proseFont
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1.3
                            color: Theme.textMuted
                        }

                        MenuRow {
                            icon: "book-open"
                            title: "Discussions"
                            onClicked: {
                                window.brandMenuOpen = false;
                                App.openUrl(window.discussionsUrl);
                            }
                        }
                        MenuRow {
                            icon: "circle-alert"
                            title: "Report a bug"
                            onClicked: {
                                window.brandMenuOpen = false;
                                App.openUrl(window.bugReportUrl);
                            }
                        }
                        MenuRow {
                            icon: "sparkles"
                            title: "Request a feature"
                            onClicked: {
                                window.brandMenuOpen = false;
                                App.openUrl(window.featureRequestUrl);
                            }
                        }
                        MenuRow {
                            icon: "copy"
                            title: "Copy diagnostics"
                            onClicked: {
                                window.brandMenuOpen = false;
                                App.copyText(App.diagnosticsText());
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
                            icon: "keyboard"
                            title: "Keyboard shortcuts"
                            shortcut: "F1"
                            onClicked: window.openShortcuts()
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
                id: aboutDialog
                anchors.centerIn: parent
                width: Math.min(460, shell.width - 48)
                height: Math.min(aboutColumn.implicitHeight + aboutFooter.implicitHeight + 66, shell.height - 48)
                radius: 18
                color: Theme.surface
                border.width: 1
                border.color: Theme.border

                Flickable {
                    id: aboutFlick
                    x: 26
                    y: 26
                    width: parent.width - 52
                    height: aboutDialog.height - 26 - 14 - aboutFooter.implicitHeight - 26
                    contentWidth: width
                    contentHeight: aboutColumn.implicitHeight
                    clip: true
                    boundsBehavior: Flickable.StopAtBounds
                    flickableDirection: Flickable.VerticalFlick
                    interactive: contentHeight > height
                    ScrollBar.vertical: AppScrollBar {
                        policy: ScrollBar.AsNeeded
                    }

                    Column {
                        id: aboutColumn
                        width: aboutFlick.width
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
                                horizontalAlignment: Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.displayFont
                                font.pixelSize: 34
                                font.weight: Font.Bold
                                color: Theme.heading
                            }

                            Text {
                                width: parent.width
                                text: "WRITE • ORGANIZE • EXPLORE"
                                horizontalAlignment: Text.AlignLeft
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
                                horizontalAlignment: Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 11
                                color: Theme.textMuted
                            }
                        }
                    }

                    Rectangle {
                        x: 0
                        width: 44
                        height: 3
                        radius: 1.5
                        color: Theme.gold
                    }

                    Text {
                        width: parent.width
                        text: "A calm Markdown editor shaped by Nordic clarity: ivory paper, deep blue ink and rune-gold details. Write Arabic or Persian from right to left while code blocks stay firmly left-to-right, and turn Mermaid fences into diagrams offline."
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignLeft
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
                            model: ["Multi-tab", "Mermaid diagrams", "RTL-aware layout", "Vazirmatn", "Cormorant Garamond", "JetBrains Mono", "Nordic palette", "Live preview"]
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

                    Flow {
                        width: parent.width
                        spacing: 7

                        AppButton {
                            label: "Discussions"
                            icon: "book-open"
                            onClicked: App.openUrl(window.discussionsUrl)
                        }
                        AppButton {
                            label: "Report a bug"
                            icon: "circle-alert"
                            onClicked: App.openUrl(window.bugReportUrl)
                        }
                        AppButton {
                            label: "Request a feature"
                            icon: "sparkles"
                            onClicked: App.openUrl(window.featureRequestUrl)
                        }
                    }

                    Text {
                        width: parent.width
                        text: "Icons by Lucide (ISC). Vazirmatn, Cormorant Garamond and JetBrains Mono are bundled under the SIL Open Font License. Mermaid diagrams render with beautiful-mermaid (MIT) and ELK (EPL-2.0)."
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignLeft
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
                                    horizontalAlignment: Text.AlignLeft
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
                                    horizontalAlignment: Text.AlignLeft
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
                        }

                        AppToolTip {
                            anchorItem: mimoraFooter
                            hovered: mimoraFooterMouse.containsMouse
                            text: "Mimora — Wisdom meets engineering"
                            delay: 500
                        }
                    }

                    }
                }

                RowLayout {
                    id: aboutFooter
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.margins: 26
                    spacing: 8

                    AppButton {
                        label: "Copy diagnostics"
                        icon: "copy"
                        onClicked: App.copyText(App.diagnosticsText())
                    }

                    Item { Layout.fillWidth: true }

                    AppButton {
                        label: "Close"
                        variant: "primary"
                        onClicked: window.closeOverlays()
                    }
                }
            }
        }

        // ===================================================================
        // Keyboard shortcuts dialog
        // ===================================================================
        Item {
            id: shortcutsLayer
            anchors.fill: parent
            visible: window.shortcutsOpen
            z: 1050

            readonly property var leftGroups: [
                {
                    title: "DOCUMENT",
                    items: [
                        { label: "New tab", keys: "Ctrl+N" },
                        { label: "Open file…", keys: "Ctrl+O" },
                        { label: "Save", keys: "Ctrl+S" },
                        { label: "Save as…", keys: "Ctrl+Shift+S" },
                        { label: "Close tab", keys: "Ctrl+W" },
                        { label: "Next / previous tab", keys: "Ctrl+Tab / Ctrl+Shift+Tab" },
                        { label: "Export as HTML…", keys: "Ctrl+Shift+H" },
                        { label: "Export as PDF…", keys: "Ctrl+Shift+P" },
                        { label: "Quit", keys: "Ctrl+Q" }
                    ]
                },
                {
                    title: "VIEW",
                    items: [
                        { label: "Write view", keys: "Ctrl+Shift+1" },
                        { label: "Split view", keys: "Ctrl+Shift+2" },
                        { label: "Read view", keys: "Ctrl+Shift+3" },
                        { label: "Toggle theme", keys: "Ctrl+Shift+D" },
                        { label: "Cycle editor direction", keys: "Ctrl+Shift+X" },
                        { label: "Larger / smaller text", keys: "Ctrl+= / Ctrl+-" },
                        { label: "Reset text size", keys: "Ctrl+0" }
                    ]
                },
                {
                    title: "HELP",
                    items: [
                        { label: "Keyboard shortcuts", keys: "F1 / Ctrl+/" },
                        { label: "Close menu or dialog", keys: "Esc" }
                    ]
                }
            ]
            readonly property var rightGroups: [
                {
                    title: "FIND & REPLACE",
                    items: [
                        { label: "Find and replace", keys: "Ctrl+F" },
                        { label: "Replace", keys: "Ctrl+H" },
                        { label: "Next / previous match", keys: "Enter / Shift+Enter" },
                        { label: "Find next / previous", keys: "F3 / Shift+F3" },
                        { label: "Close find", keys: "Esc" }
                    ]
                },
                {
                    title: "HEADINGS",
                    items: [
                        { label: "Heading 1", keys: "Ctrl+1" },
                        { label: "Heading 2", keys: "Ctrl+2" },
                        { label: "Heading 3", keys: "Ctrl+3" },
                        { label: "Heading 4", keys: "Ctrl+4" }
                    ]
                },
                {
                    title: "FORMATTING",
                    items: [
                        { label: "Bold", keys: "Ctrl+B" },
                        { label: "Italic", keys: "Ctrl+I" },
                        { label: "Link", keys: "Ctrl+K" },
                        { label: "Inline code", keys: "Ctrl+E" },
                        { label: "Code block", keys: "Ctrl+Shift+E" },
                        { label: "Undo", keys: "Ctrl+Z" },
                        { label: "Redo", keys: "Ctrl+Y" }
                    ]
                }
            ]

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
                width: Math.min(740, shell.width - 48)
                height: Math.min(720, shell.height - 48)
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
                                name: "keyboard"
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
                                text: "Keyboard shortcuts"
                                horizontalAlignment: Text.AlignLeft
                                LayoutMirroring.enabled: false
                                font.family: Theme.proseFont
                                font.pixelSize: 18
                                font.weight: Font.DemiBold
                                color: Theme.text
                            }

                            Text {
                                width: parent.width
                                text: "Keep your hands on the keyboard while you write."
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

                    Flickable {
                        id: shortcutsFlick
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        contentWidth: width
                        contentHeight: shortcutsContent.height + 4
                        boundsBehavior: Flickable.StopAtBounds
                        flickableDirection: Flickable.VerticalFlick
                        interactive: contentHeight > height

                        ScrollBar.vertical: AppScrollBar {
                            policy: ScrollBar.AsNeeded
                        }

                        Item {
                            id: shortcutsContent
                            width: shortcutsFlick.width
                            height: shortcutsColumns.height

                            Row {
                                id: shortcutsColumns
                                width: parent.width
                                height: Math.max(shortcutLeftColumn.childrenRect.height, shortcutRightColumn.childrenRect.height)
                                spacing: 24

                                Column {
                                    id: shortcutLeftColumn
                                    width: (shortcutsColumns.width - shortcutsColumns.spacing) / 2
                                    spacing: 12

                                    Repeater {
                                        model: shortcutsLayer.leftGroups
                                        delegate: Column {
                                            id: leftGroup
                                            required property var modelData
                                            width: parent ? parent.width : 0
                                            spacing: 5

                                            Text {
                                                width: parent.width
                                                text: leftGroup.modelData.title
                                                horizontalAlignment: Text.AlignLeft
                                                LayoutMirroring.enabled: false
                                                font.family: Theme.proseFont
                                                font.pixelSize: 10
                                                font.weight: Font.DemiBold
                                                font.letterSpacing: 1.3
                                                color: Theme.textMuted
                                            }

                                            Repeater {
                                                model: leftGroup.modelData.items
                                                delegate: RowLayout {
                                                    id: leftShortcutRow
                                                    required property var modelData
                                                    width: parent ? parent.width : 0
                                                    height: 24
                                                    spacing: 8

                                                    Text {
                                                        Layout.fillWidth: true
                                                        Layout.alignment: Qt.AlignVCenter
                                                        text: leftShortcutRow.modelData.label
                                                        elide: Text.ElideRight
                                                        horizontalAlignment: Text.AlignLeft
                                                        LayoutMirroring.enabled: false
                                                        font.family: Theme.proseFont
                                                        font.pixelSize: 12
                                                        color: Theme.textSecondary
                                                    }

                                                    Rectangle {
                                                        Layout.alignment: Qt.AlignVCenter
                                                        Layout.preferredWidth: leftKeys.implicitWidth + 14
                                                        Layout.preferredHeight: 21
                                                        radius: 5
                                                        color: Theme.surfaceAlt
                                                        border.width: 1
                                                        border.color: Theme.border

                                                        Text {
                                                            id: leftKeys
                                                            anchors.centerIn: parent
                                                            text: leftShortcutRow.modelData.keys
                                                            font.family: Theme.monoFont
                                                            font.pixelSize: 10
                                                            font.weight: Font.Medium
                                                            color: Theme.textSecondary
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }

                                Column {
                                    id: shortcutRightColumn
                                    width: (shortcutsColumns.width - shortcutsColumns.spacing) / 2
                                    spacing: 12

                                    Repeater {
                                        model: shortcutsLayer.rightGroups
                                        delegate: Column {
                                            id: rightGroup
                                            required property var modelData
                                            width: parent ? parent.width : 0
                                            spacing: 5

                                            Text {
                                                width: parent.width
                                                text: rightGroup.modelData.title
                                                horizontalAlignment: Text.AlignLeft
                                                LayoutMirroring.enabled: false
                                                font.family: Theme.proseFont
                                                font.pixelSize: 10
                                                font.weight: Font.DemiBold
                                                font.letterSpacing: 1.3
                                                color: Theme.textMuted
                                            }

                                            Repeater {
                                                model: rightGroup.modelData.items
                                                delegate: RowLayout {
                                                    id: rightShortcutRow
                                                    required property var modelData
                                                    width: parent ? parent.width : 0
                                                    height: 24
                                                    spacing: 8

                                                    Text {
                                                        Layout.fillWidth: true
                                                        Layout.alignment: Qt.AlignVCenter
                                                        text: rightShortcutRow.modelData.label
                                                        elide: Text.ElideRight
                                                        horizontalAlignment: Text.AlignLeft
                                                        LayoutMirroring.enabled: false
                                                        font.family: Theme.proseFont
                                                        font.pixelSize: 12
                                                        color: Theme.textSecondary
                                                    }

                                                    Rectangle {
                                                        Layout.alignment: Qt.AlignVCenter
                                                        Layout.preferredWidth: rightKeys.implicitWidth + 14
                                                        Layout.preferredHeight: 21
                                                        radius: 5
                                                        color: Theme.surfaceAlt
                                                        border.width: 1
                                                        border.color: Theme.border

                                                        Text {
                                                            id: rightKeys
                                                            anchors.centerIn: parent
                                                            text: rightShortcutRow.modelData.keys
                                                            font.family: Theme.monoFont
                                                            font.pixelSize: 10
                                                            font.weight: Font.Medium
                                                            color: Theme.textSecondary
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Text {
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignVCenter
                            text: "Ctrl+1…4 apply heading levels in Write and Split views."
                            elide: Text.ElideRight
                            horizontalAlignment: Text.AlignLeft
                            LayoutMirroring.enabled: false
                            font.family: Theme.proseFont
                            font.pixelSize: 11
                            color: Theme.textMuted
                        }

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
                                horizontalAlignment: Text.AlignLeft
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
                                horizontalAlignment: Text.AlignLeft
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
                        horizontalAlignment: Text.AlignLeft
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
                    if (Doc.openFile(url))
                        window.afterDocumentLoaded();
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
