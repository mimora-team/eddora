import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Markdown source editor: a QML TextArea with live syntax highlighting,
// paragraph direction handling and toolbar formatting commands.
Rectangle {
    id: root
    objectName: "editorPane"
    property bool loading: false
    property bool darkMode: Theme.dark
    property int fontPx: App.fontSize
    readonly property bool paneRtl: Theme.editorRtl
    readonly property bool readingMode: App.viewMode === "preview"
    property bool applyingScroll: false
    property bool prepared: false
    property int cursorLine: 1
    property int cursorColumn: 1
    property bool findOpen: false
    property string findQuery: ""
    property string replaceQuery: ""
    property bool findCaseSensitive: false
    property bool findWholeWord: false
    property bool findRegex: false
    property var findMatches: []
    property int findIndex: -1
    property string findError: ""
    property bool findSuppressRefresh: false
    property bool spellPopupOpen: false
    property int spellPopupStart: -1
    property int spellPopupLength: 0
    property string spellPopupWord: ""
    property string spellPopupLanguage: ""
    property var spellPopupSuggestions: []
    property real spellPopupX: 8
    property real spellPopupY: 8
    property bool languagePopupOpen: false
    property real languagePopupX: 8
    property real languagePopupY: 8
    readonly property string findStatus: {
        if (!findOpen)
            return "";
        if (findError.length > 0)
            return "Invalid regex";
        if (findQuery.length === 0)
            return "";
        if (findMatches.length === 0)
            return "No matches";
        return (findIndex >= 0 ? findIndex + 1 : 1) + " of " + findMatches.length;
    }

    readonly property alias editorText: editor.text
    readonly property alias canUndo: editor.canUndo
    readonly property alias canRedo: editor.canRedo
    readonly property alias cursorPosition: editor.cursorPosition

    signal textEdited()
    signal userScrolled()
    signal historyRequested()

    radius: 14
    color: Theme.editorBg
    border.width: 1
    border.color: Theme.border
    clip: true
    LayoutMirroring.enabled: paneRtl
    LayoutMirroring.childrenInherit: true

    onDarkModeChanged: Editor.setPalette(Theme.editorPalette)
    onFontPxChanged: Editor.setBasePixelSize(fontPx)
    onPaneRtlChanged: Editor.setRtl(paneRtl)
    onVisibleChanged: {
        if (!visible) {
            releaseFocus();
            closeFind(false);
            closeSpellPopups();
        }
    }
    onReadingModeChanged: {
        if (readingMode) {
            releaseFocus();
            closeFind(false);
            closeSpellPopups();
        }
    }
    onLoadingChanged: {
        if (!loading)
            updateCursorInfo();
    }

    function loadText(value) {
        loading = true;
        findOpen = false;
        closeSpellPopups();
        findQuery = "";
        replaceQuery = "";
        findMatches = [];
        findIndex = -1;
        findError = "";
        if (findField)
            findField.text = "";
        if (replaceField)
            replaceField.text = "";
        editor.text = value;
        editor.cursorPosition = 0;
        editor.deselect();
        loading = false;
        Editor.refreshLayout();
        Editor.clearUndoHistory();
        updateCursorInfo();
        Qt.callLater(function() {
            if (scroll.contentItem) {
                applyingScroll = true;
                scroll.contentItem.contentY = 0;
                scroll.contentItem.contentX = 0;
                applyingScroll = false;
            }
        });
    }

    function focusEditor() {
        if (!readingMode)
            editor.forceActiveFocus();
    }

    function releaseFocus() {
        if (editor.activeFocus)
            editor.focus = false;
    }

    function topLine() {
        if (!scroll || !editor)
            return 1;
        const p = editor.mapFromItem(scroll, Math.max(1, scroll.width / 2), 1);
        const pos = editor.positionAt(p.x, p.y);
        if (pos < 0)
            return 1;
        return Editor.cursorLineColumn(pos).x;
    }

    function scrollRatio() {
        if (!scroll.contentItem || scroll.contentItem.height <= 0)
            return 0;
        const maxY = scroll.contentItem.contentHeight - scroll.contentItem.height;
        if (maxY <= 0)
            return 0;
        const contentY = scroll.contentItem.contentY;
        if (contentY <= 0.5)
            return 0;
        if (contentY >= maxY - 0.5)
            return 1;
        const totalLines = Math.max(2, Doc.lineCount);
        return Math.max(0, Math.min(1, (topLine() - 1) / (totalLines - 1)));
    }

    function setScrollRatio(ratio) {
        if (!scroll.contentItem || scroll.contentItem.height <= 0)
            return;
        const maxY = Math.max(0, scroll.contentItem.contentHeight - scroll.contentItem.height);
        const clamped = Math.max(0, Math.min(1, ratio));
        let targetY = clamped * maxY;
        if (clamped > 0 && clamped < 1) {
            const totalLines = Math.max(2, Doc.lineCount);
            const line = Math.round(clamped * (totalLines - 1)) + 1;
            const rect = editor.positionToRectangle(Editor.positionForLine(line));
            targetY = Math.max(0, Math.min(maxY, rect.y - editor.topPadding));
        }
        applyingScroll = true;
        scroll.contentItem.contentY = targetY;
        applyingScroll = false;
    }

    function pageScroll(direction) {
        if (!scroll.contentItem || scroll.contentItem.height <= 0)
            return;
        const flick = scroll.contentItem;
        const margin = 28;
        const page = Math.max(40, flick.height - margin * 2);
        const maxY = Math.max(0, flick.contentHeight - flick.height);
        const currentY = flick.contentY;
        const targetY = Math.max(0, Math.min(maxY, currentY + direction * page));

        const cursorRect = editor.cursorRectangle;
        const desiredY = Math.max(margin, Math.min(flick.contentHeight - margin,
                                                   cursorRect.y + direction * page));
        const desiredX = Math.max(0, Math.min(editor.width, cursorRect.x + 1));
        const pos = editor.positionAt(desiredX, desiredY);
        if (pos >= 0)
            editor.cursorPosition = pos;

        applyingScroll = true;
        flick.contentY = targetY;
        applyingScroll = false;
        editor.forceActiveFocus();
        updateCursorInfo();
    }

    function updateCursorInfo() {
        const info = Editor.cursorLineColumn(editor.cursorPosition);
        cursorLine = info.x;
        cursorColumn = info.y;
    }

    // -----------------------------------------------------------------------
    // Spell suggestions and language picker popups
    // -----------------------------------------------------------------------

    function closeSpellPopups() {
        spellPopupOpen = false;
        languagePopupOpen = false;
    }

    function closeSpellPopup() {
        spellPopupOpen = false;
        Qt.callLater(function() { root.focusEditor(); });
    }

    function showSpellPopup(info) {
        spellPopupWord = info.word;
        spellPopupStart = info.start;
        spellPopupLength = info.length;
        spellPopupLanguage = info.languageName || "";
        spellPopupSuggestions = info.suggestions || [];
        const start = Math.max(0, info.start);
        const rect = editor.positionToRectangle(start);
        const point = editor.mapToItem(root, rect.x, rect.y);
        const estimatedHeight = 124 + Math.max(1, spellPopupSuggestions.length) * 30;
        let x = point.x;
        let y = point.y + rect.height + 8;
        x = Math.max(8, Math.min(x, root.width - 296));
        if (y + estimatedHeight > root.height - 8)
            y = Math.max(8, point.y - estimatedHeight - 8);
        spellPopupX = x;
        spellPopupY = y;
        languagePopupOpen = false;
        spellPopupOpen = true;
    }

    function applySpellSuggestion(suggestion) {
        if (spellPopupStart < 0)
            return;
        if (Editor.replaceTextRange(spellPopupStart, spellPopupLength, suggestion))
            root.closeSpellPopup();
        else
            closeSpellPopups();
    }

    function ignoreSpellWord() {
        const word = spellPopupWord;
        closeSpellPopups();
        if (word.length > 0)
            Editor.ignoreSpellingWord(word);
        Qt.callLater(function() { root.focusEditor(); });
    }

    function addSpellWord() {
        const word = spellPopupWord;
        closeSpellPopups();
        if (word.length > 0)
            Editor.addSpellingWord(word);
        Qt.callLater(function() { root.focusEditor(); });
    }

    function openLanguagePopup(anchor) {
        if (!anchor)
            return;
        const point = anchor.mapToItem(root, 0, 0);
        languagePopupX = Math.max(8, Math.min(point.x, root.width - 236));
        languagePopupY = point.y + anchor.height + 6;
        spellPopupOpen = false;
        languagePopupOpen = true;
    }

    function openLanguageMenu() {
        openLanguagePopup(languageButton);
    }

    function openSpellPopupAt(position) {
        if (root.spellPopupOpen || root.languagePopupOpen)
            return false;
        const info = Editor.spellingInfoAt(position);
        if (!info || info.misspelled !== true)
            return false;
        showSpellPopup(info);
        return true;
    }

    // -----------------------------------------------------------------------
    // Find and replace
    // -----------------------------------------------------------------------

    function revealRange(start) {
        if (!scroll || !scroll.contentItem)
            return;
        const flick = scroll.contentItem;
        const rect = editor.positionToRectangle(start);
        const margin = 36;
        let target = flick.contentY;
        if (rect.y < flick.contentY + margin)
            target = rect.y - margin;
        else if (rect.y + rect.height > flick.contentY + scroll.height - margin)
            target = rect.y + rect.height - scroll.height + margin;
        const maxY = Math.max(0, flick.contentHeight - flick.height);
        target = Math.max(0, Math.min(maxY, target));
        if (Math.abs(target - flick.contentY) > 0.5) {
            applyingScroll = true;
            flick.contentY = target;
            applyingScroll = false;
        }
    }

    function refreshFind(keepSelection, anchor) {
        if (!findOpen) {
            findMatches = [];
            findIndex = -1;
            findError = "";
            return;
        }
        const result = Editor.findMatches(editor.text, findQuery, replaceQuery,
                                          findCaseSensitive, findWholeWord, findRegex);
        findError = result.error || "";
        findMatches = result.matches || [];
        if (findMatches.length === 0) {
            findIndex = -1;
            return;
        }
        if (keepSelection) {
            const selStart = Math.min(editor.selectionStart, editor.selectionEnd);
            const selEnd = Math.max(editor.selectionStart, editor.selectionEnd);
            for (let i = 0; i < findMatches.length; ++i) {
                const m = findMatches[i];
                if (m.start === selStart && m.start + m.length === selEnd) {
                    findIndex = i;
                    return;
                }
            }
        }
        const cursor = (anchor !== undefined && anchor !== null) ? anchor : editor.cursorPosition;
        let index = 0;
        for (let i = 0; i < findMatches.length; ++i) {
            if (findMatches[i].start >= cursor) {
                index = i;
                break;
            }
        }
        if (findMatches[findMatches.length - 1].start < cursor)
            index = 0;
        selectMatch(index);
    }

    function selectMatch(index) {
        if (index < 0 || index >= findMatches.length)
            return;
        findIndex = index;
        const m = findMatches[index];
        editor.select(m.start, m.start + m.length);
        revealRange(m.start);
    }

    function openFind(focusReplace) {
        if (readingMode)
            return;
        const selStart = Math.min(editor.selectionStart, editor.selectionEnd);
        const selEnd = Math.max(editor.selectionStart, editor.selectionEnd);
        if (selEnd > selStart && selEnd - selStart <= 200) {
            const selected = editor.text.substring(selStart, selEnd);
            if (selected.indexOf("\n") < 0) {
                findQuery = selected;
                findField.text = selected;
            }
        }
        if (!findOpen) {
            findOpen = true;
            findIndex = -1;
        }
        refreshFind(true);
        Qt.callLater(function() {
            if (focusReplace) {
                replaceField.forceActiveFocus();
                replaceField.selectAll();
            } else {
                findField.forceActiveFocus();
                findField.selectAll();
            }
        });
    }

    function closeFind(refocus) {
        if (!findOpen && findMatches.length === 0)
            return;
        findOpen = false;
        findMatches = [];
        findIndex = -1;
        findError = "";
        if (refocus !== false && !readingMode)
            Qt.callLater(function() { editor.forceActiveFocus(); });
    }

    function stepFind(direction) {
        if (!findOpen) {
            openFind(false);
            return;
        }
        if (findMatches.length === 0) {
            refreshFind(false);
            return;
        }
        if (findIndex < 0) {
            selectMatch(direction >= 0 ? 0 : findMatches.length - 1);
            return;
        }
        const next = (findIndex + direction + findMatches.length) % findMatches.length;
        selectMatch(next);
    }

    function findNext() { stepFind(1); }
    function findPrevious() { stepFind(-1); }

    function toggleFindOption(key) {
        if (key === "case")
            findCaseSensitive = !findCaseSensitive;
        else if (key === "word")
            findWholeWord = !findWholeWord;
        else if (key === "regex")
            findRegex = !findRegex;
        refreshFind(true);
    }

    function replaceCurrent() {
        if (!findOpen || findError.length > 0)
            return;
        if (findMatches.length === 0) {
            refreshFind(false);
            return;
        }
        if (findIndex < 0) {
            findNext();
            return;
        }
        const m = findMatches[findIndex];
        const insertAt = m.start + m.replacement.length;
        findSuppressRefresh = true;
        Editor.applyReplacements([{ start: m.start, length: m.length, text: m.replacement }]);
        findSuppressRefresh = false;
        updateCursorInfo();
        refreshFind(false, insertAt);
    }

    function replaceAll() {
        if (!findOpen || findError.length > 0 || findMatches.length === 0)
            return;
        const replacements = [];
        for (let i = 0; i < findMatches.length; ++i) {
            const m = findMatches[i];
            replacements.push({ start: m.start, length: m.length, text: m.replacement });
        }
        findSuppressRefresh = true;
        const applied = Editor.applyReplacements(replacements);
        findSuppressRefresh = false;
        updateCursorInfo();
        refreshFind(false, 0);
        if (applied > 0) {
            const win = root.Window.window;
            if (win && win.showToast !== undefined)
                win.showToast("Replaced " + applied + (applied === 1 ? " match" : " matches"));
        }
    }

    function handleListEnter() {
        if (editor.selectionStart !== editor.selectionEnd)
            return false;
        const pos = editor.cursorPosition;
        const text = editor.text;
        const lineStart = pos === 0 ? 0 : text.lastIndexOf("\n", pos - 1) + 1;
        let lineEnd = text.indexOf("\n", pos);
        if (lineEnd === -1)
            lineEnd = text.length;
        const line = text.substring(lineStart, lineEnd);
        const action = Editor.listEnterAction(line, pos - lineStart);
        if (!action.handled)
            return false;
        if (action.clearLine) {
            replaceRange(lineStart, lineEnd, "", 0, 0);
            return true;
        }
        replaceRange(pos, pos, action.insertText,
                     action.cursorOffset, action.cursorOffset);
        return true;
    }

    function toggleTaskLine(lineNumber) {
        if (lineNumber < 0)
            return;
        const text = editor.text;
        let start = 0;
        for (let line = 0; line < lineNumber; ++line) {
            const next = text.indexOf("\n", start);
            if (next === -1)
                return;
            start = next + 1;
        }
        let end = text.indexOf("\n", start);
        if (end === -1)
            end = text.length;
        const line = text.substring(start, end);
        const updated = Editor.toggleTaskInLine(line);
        if (updated === line)
            return;
        const savedCursor = editor.cursorPosition;
        editor.remove(start, end);
        editor.insert(start, updated);
        editor.cursorPosition = Math.min(savedCursor, editor.text.length);
        updateCursorInfo();
    }

    // -----------------------------------------------------------------------
    // Formatting commands
    // -----------------------------------------------------------------------

    function replaceRange(start, end, replacement, selectFrom, selectTo) {
        editor.remove(start, end);
        editor.insert(start, replacement);
        if (selectFrom === undefined || selectFrom === null) {
            const at = start + replacement.length;
            editor.select(at, at);
        } else {
            editor.select(start + selectFrom, start + selectTo);
        }
        editor.forceActiveFocus();
        updateCursorInfo();
    }

    function wrapInline(prefix, suffix, placeholder) {
        const start = Math.min(editor.selectionStart, editor.selectionEnd);
        const end = Math.max(editor.selectionStart, editor.selectionEnd);
        const text = editor.text;
        const selected = text.substring(start, end);

        // Toggle off when the selection is already wrapped.
        if (start >= prefix.length && text.substring(start - prefix.length, start) === prefix
                && text.substring(end, end + suffix.length) === suffix) {
            replaceRange(start - prefix.length, end + suffix.length, selected, 0, selected.length);
            return;
        }

        if (start === end) {
            const snippet = prefix + placeholder + suffix;
            replaceRange(start, end, snippet, prefix.length, prefix.length + placeholder.length);
        } else {
            replaceRange(start, end, prefix + selected + suffix, prefix.length, prefix.length + selected.length);
        }
    }

    function lineRange() {
        const text = editor.text;
        const start = Math.min(editor.selectionStart, editor.selectionEnd);
        const end = Math.max(editor.selectionStart, editor.selectionEnd);
        const lineStart = start === 0 ? 0 : text.lastIndexOf("\n", start - 1) + 1;
        let lineEnd;
        if (end > start && text.charAt(end - 1) === "\n") {
            lineEnd = end - 1;
        } else {
            const nextNewline = text.indexOf("\n", end);
            lineEnd = nextNewline === -1 ? text.length : nextNewline;
        }
        return { start: lineStart, end: lineEnd, hasSelection: end > start };
    }

    function applyLineTransform(transform) {
        const range = lineRange();
        const block = editor.text.substring(range.start, range.end);
        const lines = block.split("\n");
        const out = transform(lines);
        const replacement = out.join("\n");
        if (range.hasSelection) {
            replaceRange(range.start, range.end, replacement, 0, replacement.length);
        } else {
            replaceRange(range.start, range.end, replacement, null, null);
        }
    }

    function headingCommand(level) {
        const prefix = "#".repeat(level) + " ";
        applyLineTransform(function(lines) {
            const nonEmpty = lines.filter(function(l) { return l.trim().length > 0; });
            const headingRe = /^ {0,3}#{1,6}[ \t]+/;
            const already = nonEmpty.length > 0 && nonEmpty.every(function(l) {
                return l.indexOf(prefix) === 0;
            });
            return lines.map(function(line) {
                if (line.trim().length === 0)
                    return lines.length === 1 ? prefix : line;
                const stripped = line.replace(headingRe, "");
                return (already ? "" : prefix) + stripped;
            });
        });
    }

    function listCommand(kind) {
        const anyMarkerRe = /^(\s*)(?:[-*+]|\d+[.)])\s+(?:\[[ xX]\]\s+)?/;
        const bulletRe = /^\s*[-*+]\s+(?!\[[ xX]\])/;
        const orderedRe = /^\s*\d+[.)]\s+/;
        const taskRe = /^\s*[-*+]\s+\[[ xX]\]\s+/;
        let counter = 0;

        applyLineTransform(function(lines) {
            const nonEmpty = lines.filter(function(l) { return l.trim().length > 0; });
            let already = false;
            if (nonEmpty.length > 0) {
                if (kind === "bullet")
                    already = nonEmpty.every(function(l) { return bulletRe.test(l); });
                else if (kind === "ordered")
                    already = nonEmpty.every(function(l) { return orderedRe.test(l); });
                else
                    already = nonEmpty.every(function(l) { return taskRe.test(l); });
            }

            return lines.map(function(line) {
                if (line.trim().length === 0)
                    return line;
                const indentMatch = line.match(/^(\s*)/);
                const indent = indentMatch ? indentMatch[1] : "";
                let content = line.replace(anyMarkerRe, "");
                if (already)
                    return indent + content;
                if (kind === "bullet")
                    return indent + "- " + content;
                if (kind === "task")
                    return indent + "- [ ] " + content;
                counter += 1;
                return indent + counter + ". " + content;
            });
        });
    }

    function quoteCommand() {
        applyLineTransform(function(lines) {
            const nonEmpty = lines.filter(function(l) { return l.trim().length > 0; });
            const already = nonEmpty.length > 0 && nonEmpty.every(function(l) {
                return /^\s*>/.test(l);
            });
            return lines.map(function(line) {
                if (line.trim().length === 0)
                    return line;
                if (already)
                    return line.replace(/^(\s*)>\s?/, "$1");
                return "> " + line;
            });
        });
    }

    function codeBlockCommand() {
        const range = lineRange();
        const text = editor.text;
        const block = text.substring(range.start, range.end);
        const placeholder = "code";
        const wasEmptyLine = !range.hasSelection && block.trim().length === 0;

        if (wasEmptyLine) {
            const wrapped = "```\n" + placeholder + "\n```";
            replaceRange(range.start, range.end, wrapped, 4, 4 + placeholder.length);
            return;
        }

        const trimmed = block.trim();
        const fenceMatch = trimmed.match(/^(`{3,}|~{3,})[^\n]*\n?([\s\S]*?)\n?\1\s*$/);
        if (fenceMatch) {
            const inner = fenceMatch[2];
            replaceRange(range.start, range.end, inner, 0, inner.length);
            return;
        }
        const wrapped = "```\n" + block + "\n```";
        replaceRange(range.start, range.end, wrapped, 4, 4 + block.length);
    }

    function linkCommand() {
        const start = Math.min(editor.selectionStart, editor.selectionEnd);
        const end = Math.max(editor.selectionStart, editor.selectionEnd);
        const selected = editor.text.substring(start, end);
        const url = "https://";
        if (start === end) {
            const label = "link text";
            const snippet = "[" + label + "](" + url + ")";
            replaceRange(start, end, snippet, 1, 1 + label.length);
        } else {
            const snippet = "[" + selected + "](" + url + ")";
            const urlStart = selected.length + 3;
            replaceRange(start, end, snippet, urlStart, urlStart + url.length);
        }
    }

    function tableCommand() {
        const range = lineRange();
        const block = editor.text.substring(range.start, range.end);
        const firstHeader = "Header 1";
        const header = "| Header 1 | Header 2 | Header 3 |";
        const separator = "| --- | --- | --- |";
        const row = "|  |  |  |";
        const snippet = header + "\n" + separator + "\n" + row + "\n" + row;
        const selectFrom = 2;
        const selectTo = selectFrom + firstHeader.length;
        if (range.hasSelection || block.trim().length === 0) {
            replaceRange(range.start, range.end, snippet, selectFrom, selectTo);
        } else {
            const at = range.end;
            const prefix = "\n\n";
            replaceRange(at, at, prefix + snippet,
                         prefix.length + selectFrom, prefix.length + selectTo);
        }
    }

    function applyCommand(command) {
        switch (command) {
        case "bold":
            wrapInline("**", "**", "bold text");
            break;
        case "italic":
            wrapInline("*", "*", "italic text");
            break;
        case "strike":
            wrapInline("~~", "~~", "strikethrough");
            break;
        case "inlineCode": {
            const start = Math.min(editor.selectionStart, editor.selectionEnd);
            const end = Math.max(editor.selectionStart, editor.selectionEnd);
            const selected = editor.text.substring(start, end);
            const fence = selected.indexOf("`") >= 0 ? "``" : "`";
            wrapInline(fence, fence, "code");
            break;
        }
        case "codeblock":
            codeBlockCommand();
            break;
        case "quote":
            quoteCommand();
            break;
        case "bullet":
            listCommand("bullet");
            break;
        case "ordered":
            listCommand("ordered");
            break;
        case "task":
            listCommand("task");
            break;
        case "link":
            linkCommand();
            break;
        case "table":
            tableCommand();
            break;
        case "heading1":
            headingCommand(1);
            break;
        case "heading2":
            headingCommand(2);
            break;
        case "heading3":
            headingCommand(3);
            break;
        case "heading4":
            headingCommand(4);
            break;
        case "undo":
            editor.undo();
            break;
        case "redo":
            editor.redo();
            break;
        default:
            break;
        }
    }

    function prepare() {
        if (prepared)
            return;
        prepared = true;
        const wasLoading = loading;
        loading = true;
        Editor.attach(editor.textDocument, Theme.editorPalette, Theme.monoFont);
        Editor.setBasePixelSize(fontPx);
        Editor.setRtl(paneRtl);
        Editor.setSpellCheck(App.spellCheck);
        Editor.setSpellLanguage(App.spellLanguage);
        loading = wasLoading;
        updateCursorInfo();
    }

    Component.onCompleted: prepare()

    // -----------------------------------------------------------------------
    // Pane header
    // -----------------------------------------------------------------------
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
            color: Theme.border
            opacity: 0.75
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 16
            anchors.rightMargin: 8
            spacing: 6

            Row {
                Layout.alignment: Qt.AlignVCenter
                spacing: 7

                Icon {
                    anchors.verticalCenter: parent.verticalCenter
                    name: "square-pen"
                    size: 14
                    color: Theme.textSecondary
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "MARKDOWN"
                    font.family: Theme.proseFont
                    font.pixelSize: 11
                    font.weight: Font.DemiBold
                    font.letterSpacing: 1.4
                    color: Theme.textSecondary
                }
            }

            Item { Layout.fillWidth: true }

            // Click to switch the editor direction manually between RTL and
            // LTR. The preview always follows automatic document detection.
            Rectangle {
                id: directionButton
                Layout.alignment: Qt.AlignVCenter
                readonly property bool editorRtl: root.paneRtl
                width: directionRow.implicitWidth + 18
                height: 24
                radius: 7
                color: editorRtl ? Theme.accentSoft : Theme.surfaceAlt
                border.width: 1
                border.color: directionMouse.containsMouse ? Theme.borderStrong
                                                              : (editorRtl ? Theme.accentBorder : Theme.border)
                Behavior on color { ColorAnimation { duration: 110 } }

                Row {
                    id: directionRow
                    anchors.centerIn: parent
                    spacing: 5

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: directionButton.editorRtl ? "RTL" : "LTR"
                        font.family: Theme.proseFont
                        font.pixelSize: 10
                        font.weight: Font.DemiBold
                        font.letterSpacing: 0.6
                        color: directionButton.editorRtl ? Theme.accent : Theme.textSecondary
                    }

                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        name: "arrow-right-left"
                        size: 12
                        color: directionButton.editorRtl ? Theme.accent : Theme.textSecondary
                    }
                }

                MouseArea {
                    id: directionMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: App.editorDirectionMode = directionButton.editorRtl ? "ltr" : "rtl"
                }

                AppToolTip {
                    anchorItem: directionButton
                    hovered: directionMouse.containsMouse
                    text: directionButton.editorRtl ? "Editor direction: RTL. Click to switch to LTR."
                                                    : "Editor direction: LTR. Click to switch to RTL."
                    delay: 500
                }
            }

            IconButton {
                Layout.alignment: Qt.AlignVCenter
                buttonSize: 28
                iconSize: 15
                radius: 7
                icon: "arrow-up-down"
                tooltip: App.syncScroll ? "Scroll sync is on (click to turn off)" : "Scroll sync is off (click to turn on)"
                active: App.syncScroll
                showActive: App.syncScroll
                onClicked: App.toggleSyncScroll()
            }

            IconButton {
                Layout.alignment: Qt.AlignVCenter
                buttonSize: 28
                iconSize: 15
                radius: 7
                icon: "wrap-text"
                tooltip: App.editorWrap ? "Line wrap is on (click to turn off)" : "Line wrap is off (click to turn on)"
                active: App.editorWrap
                showActive: App.editorWrap
                onClicked: App.toggleWrap()
            }
        }
    }

    // -----------------------------------------------------------------------
    // Formatting bar (top of the Write pane)
    // -----------------------------------------------------------------------
    Rectangle {
        id: formatBar
        anchors.top: paneHeader.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        height: 38
        color: "transparent"
        // The formatting bar is a fixed LTR control surface even while the
        // editor pane and its prose switch to RTL.
        LayoutMirroring.enabled: false
        LayoutMirroring.childrenInherit: false

        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: Theme.border
            opacity: 0.55
        }

        Flickable {
            id: formatFlick
            anchors.fill: parent
            clip: true
            LayoutMirroring.enabled: false
            LayoutMirroring.childrenInherit: false
            contentWidth: Math.max(width, formatRow.implicitWidth + 16)
            contentHeight: height
            boundsBehavior: Flickable.StopAtBounds
            flickableDirection: Flickable.HorizontalFlick
            interactive: contentWidth > width

            ScrollBar.horizontal: AppScrollBar {
                policy: formatFlick.contentWidth > formatFlick.width + 1 ? ScrollBar.AsNeeded
                                                                        : ScrollBar.AlwaysOff
                barColor: Theme.scrollbar
                activeColor: Theme.accent
            }

            Row {
                id: formatRow
                LayoutMirroring.enabled: false
                LayoutMirroring.childrenInherit: false
                x: Math.max(8, Math.round((formatFlick.width - formatRow.implicitWidth) / 2))
                y: Math.round((formatFlick.height - height) / 2)
                height: 26
                spacing: 1

                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "heading-1"
                    tooltip: "Heading 1  ·  Ctrl+1"
                    onClicked: root.applyCommand("heading1")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "heading-2"
                    tooltip: "Heading 2  ·  Ctrl+2"
                    onClicked: root.applyCommand("heading2")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "heading-3"
                    tooltip: "Heading 3  ·  Ctrl+3"
                    onClicked: root.applyCommand("heading3")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "heading-4"
                    tooltip: "Heading 4  ·  Ctrl+4"
                    onClicked: root.applyCommand("heading4")
                }

                Item {
                    width: 7
                    height: 26
                    Rectangle {
                        anchors.centerIn: parent
                        width: 1
                        height: 17
                        color: Theme.border
                    }
                }

                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "bold"
                    tooltip: "Bold  ·  Ctrl+B"
                    onClicked: root.applyCommand("bold")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "italic"
                    tooltip: "Italic  ·  Ctrl+I"
                    onClicked: root.applyCommand("italic")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "strikethrough"
                    tooltip: "Strikethrough"
                    onClicked: root.applyCommand("strike")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "code"
                    tooltip: "Inline code  ·  Ctrl+E"
                    onClicked: root.applyCommand("inlineCode")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "square-code"
                    tooltip: "Code block  ·  Ctrl+Shift+E"
                    onClicked: root.applyCommand("codeblock")
                }

                Item {
                    width: 7
                    height: 26
                    Rectangle {
                        anchors.centerIn: parent
                        width: 1
                        height: 17
                        color: Theme.border
                    }
                }

                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "text-quote"
                    tooltip: "Quote"
                    onClicked: root.applyCommand("quote")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "list"
                    tooltip: "Bulleted list"
                    onClicked: root.applyCommand("bullet")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "list-ordered"
                    tooltip: "Numbered list"
                    onClicked: root.applyCommand("ordered")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "list-todo"
                    tooltip: "Task list"
                    onClicked: root.applyCommand("task")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "link"
                    tooltip: "Link  ·  Ctrl+K"
                    onClicked: root.applyCommand("link")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "table"
                    tooltip: "Insert table"
                    onClicked: root.applyCommand("table")
                }

                Item {
                    width: 7
                    height: 26
                    Rectangle {
                        anchors.centerIn: parent
                        width: 1
                        height: 17
                        color: Theme.border
                    }
                }

                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "undo-2"
                    enabled: root.canUndo
                    tooltip: "Undo  ·  Ctrl+Z"
                    onClicked: root.applyCommand("undo")
                }
                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "redo-2"
                    enabled: root.canRedo
                    tooltip: "Redo  ·  Ctrl+Y"
                    onClicked: root.applyCommand("redo")
                }

                Item {
                    width: 7
                    height: 26
                    Rectangle {
                        anchors.centerIn: parent
                        width: 1
                        height: 17
                        color: Theme.border
                    }
                }

                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "clock"
                    tooltip: "Edit history  ·  Ctrl+Shift+G"
                    onClicked: root.historyRequested()
                }

                IconButton {
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "spell-check"
                    active: App.spellCheck
                    showActive: App.spellCheck
                    tooltip: App.spellCheck ? "Spell check is on (click to turn off)"
                                            : "Spell check is off (click to turn on)"
                    onClicked: App.toggleSpellCheck()
                }

                IconButton {
                    id: languageButton
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 7
                    icon: "languages"
                    active: root.languagePopupOpen
                    showActive: root.languagePopupOpen
                    tooltip: "Spell language: "
                             + (App.spellLanguage === "auto" ? "Detect automatically"
                                                             : App.spellLanguage)
                    onClicked: {
                        if (root.languagePopupOpen)
                            root.closeSpellPopups();
                        else
                            root.openLanguageMenu();
                    }
                }
            }
        }
    }

    // -----------------------------------------------------------------------
    // Editor
    // -----------------------------------------------------------------------
    ScrollView {
        id: scroll
        objectName: "editorScroll"
        anchors.top: formatBar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        clip: true
        contentWidth: App.editorWrap ? scroll.width : Math.max(scroll.width, editor.contentWidth + 64)
        contentHeight: editor.height

        // Custom ScrollView bars are not positioned by the Basic style; bind
        // them explicitly so the thumb spans the real track and is draggable.
        ScrollBar.vertical: AppScrollBar {
            parent: scroll
            z: 2
            x: root.paneRtl ? 0 : scroll.width - width
            y: 0
            height: scroll.height
            policy: ScrollBar.AsNeeded
        }
        ScrollBar.horizontal: AppScrollBar {
            parent: scroll
            z: 2
            x: 0
            y: scroll.height - height
            width: scroll.width
            policy: App.editorWrap ? ScrollBar.AlwaysOff : ScrollBar.AsNeeded
        }

        TextArea {
            id: editor
            objectName: "editorArea"
            LayoutMirroring.enabled: false
            width: App.editorWrap ? scroll.width
                                  : Math.max(scroll.width, contentWidth + 64)
            // TextEdit.contentHeight excludes the top/bottom padding offsets;
            // include them so the final wrapped lines can scroll fully into
            // view instead of being clipped by the bottom padding.
            height: Math.max(scroll.height, topPadding + contentHeight + bottomPadding)
            wrapMode: App.editorWrap ? TextEdit.Wrap : TextEdit.NoWrap
            textFormat: TextEdit.PlainText
            readOnly: root.readingMode
            activeFocusOnPress: !root.readingMode
            selectByMouse: true
            persistentSelection: true
            leftPadding: 30
            rightPadding: 30
            topPadding: 22 + (root.findOpen ? findPanel.height + 10 : 0)
            bottomPadding: 72
            background: null
            font.family: Theme.proseFont
            font.pixelSize: App.fontSize
            color: Theme.text
            selectionColor: Theme.selection
            selectedTextColor: Theme.selectionText
            horizontalAlignment: root.paneRtl ? TextEdit.AlignRight : TextEdit.AlignLeft
            placeholderText: "Start writing Markdown…"
            placeholderTextColor: Theme.textMuted
            tabStopDistance: font.pixelSize * 2.4

            cursorDelegate: Rectangle {
                width: 2
                height: Math.round(editor.font.pixelSize * 1.45)
                radius: 1
                color: Theme.accent
                // QQuickTextEdit hides its cursor item when scrolling moves
                // the caret outside the viewport, but does not restore it when
                // a click later moves the caret back into view. Recompute the
                // intersection from the cursor rectangle and the viewport so
                // the caret always reappears after scrolling and clicking.
                visible: editor.cursorVisible
                         && scroll.contentItem !== null
                         && editor.cursorRectangle.x + editor.cursorRectangle.width
                            > scroll.contentItem.contentX
                         && editor.cursorRectangle.x
                            < scroll.contentItem.contentX + scroll.width
                         && editor.cursorRectangle.y + editor.cursorRectangle.height
                            > scroll.contentItem.contentY
                         && editor.cursorRectangle.y
                            < scroll.contentItem.contentY + scroll.height
            }

            onTextChanged: {
                // QQuickTextEdit also emits textChanged for selection-only
                // changes such as find-match highlighting; ignore those so
                // they never mark the document dirty or recurse into find.
                if (!root.loading && text !== Doc.text) {
                    Doc.updateText(text);
                    root.textEdited();
                    if (root.findOpen && !root.findSuppressRefresh)
                        root.refreshFind(true);
                }
            }
            onCursorPositionChanged: root.updateCursorInfo()
            Keys.onPressed: function(event) {
                if (event.key === Qt.Key_PageDown) {
                    root.pageScroll(1);
                    event.accepted = true;
                } else if (event.key === Qt.Key_PageUp) {
                    root.pageScroll(-1);
                    event.accepted = true;
                } else if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter)
                           && !(event.modifiers & Qt.ShiftModifier)
                           && !(event.modifiers & Qt.ControlModifier)) {
                    if (root.handleListEnter())
                        event.accepted = true;
                }
            }

            TapHandler {
                acceptedButtons: Qt.LeftButton
                gesturePolicy: TapHandler.ReleaseWithinBounds
                onSingleTapped: function(eventPoint, button) {
                    const pos = editor.positionAt(eventPoint.position.x, eventPoint.position.y);
                    if (pos >= 0)
                        root.openSpellPopupAt(pos);
                }
            }

            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.RightButton
                onPressed: function(mouse) {
                    const pos = editor.positionAt(mouse.x, mouse.y);
                    if (pos >= 0 && root.openSpellPopupAt(pos))
                        mouse.accepted = true;
                    else
                        mouse.accepted = false;
                }
            }
        }
    }

    // -----------------------------------------------------------------------
    // Find and replace panel
    // -----------------------------------------------------------------------
    Rectangle {
        id: findPanel
        visible: root.findOpen
        z: 20
        anchors.top: scroll.top
        anchors.right: parent.right
        anchors.topMargin: 8
        anchors.rightMargin: 14
        width: Math.min(560, root.width - 28)
        height: findColumn.implicitHeight + 20
        radius: 10
        color: Theme.surface
        border.width: 1
        border.color: Theme.borderStrong

        ColumnLayout {
            id: findColumn
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 10
            spacing: 6

            RowLayout {
                Layout.fillWidth: true
                spacing: 5

                Icon {
                    Layout.alignment: Qt.AlignVCenter
                    name: "search"
                    size: 14
                    color: Theme.textMuted
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.minimumWidth: 60
                    Layout.preferredHeight: 30
                    radius: 7
                    color: Theme.surfaceAlt
                    border.width: 1
                    border.color: findField.activeFocus ? Theme.accent : Theme.border

                    Text {
                        anchors.fill: parent
                        anchors.leftMargin: 9
                        anchors.rightMargin: 9
                        visible: findField.text.length === 0
                        text: "Find"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 13
                        color: Theme.textMuted
                    }

                    TextInput {
                        id: findField
                        objectName: "findField"
                        anchors.fill: parent
                        anchors.leftMargin: 9
                        anchors.rightMargin: 9
                        verticalAlignment: TextInput.AlignVCenter
                        LayoutMirroring.enabled: false
                        horizontalAlignment: TextInput.AlignLeft
                        selectByMouse: true
                        clip: true
                        font.family: Theme.proseFont
                        font.pixelSize: 13
                        color: Theme.text
                        selectionColor: Theme.selection
                        selectedTextColor: Theme.selectionText
                        onTextEdited: {
                            root.findQuery = text;
                            root.refreshFind(false);
                        }
                        Keys.onPressed: function(event) {
                            if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                                if (event.modifiers & Qt.ShiftModifier)
                                    root.findPrevious();
                                else
                                    root.findNext();
                                event.accepted = true;
                            } else if (event.key === Qt.Key_Escape) {
                                root.closeFind();
                                event.accepted = true;
                            }
                        }
                    }
                }

                Repeater {
                    model: [
                        { key: "case", label: "Aa", tooltip: "Match case" },
                        { key: "word", label: "ab", tooltip: "Whole word" },
                        { key: "regex", label: ".*", tooltip: "Regular expression" }
                    ]
                    delegate: Rectangle {
                        id: findOption
                        required property var modelData
                        readonly property bool active: modelData.key === "case" ? root.findCaseSensitive
                                                      : modelData.key === "word" ? root.findWholeWord
                                                      : root.findRegex
                        Layout.alignment: Qt.AlignVCenter
                        Layout.preferredWidth: 26
                        Layout.preferredHeight: 26
                        radius: 6
                        color: active ? Theme.accentSoft
                                      : (optionMouse.containsMouse ? Theme.hover : "transparent")
                        border.width: active ? 1 : 0
                        border.color: Theme.accentBorder
                        Behavior on color { ColorAnimation { duration: 100 } }

                        Text {
                            anchors.centerIn: parent
                            text: findOption.modelData.label
                            font.family: Theme.proseFont
                            font.pixelSize: 11
                            font.weight: Font.DemiBold
                            color: findOption.active ? Theme.accent : Theme.textSecondary
                        }

                        MouseArea {
                            id: optionMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.toggleFindOption(findOption.modelData.key)
                        }

                        AppToolTip {
                            anchorItem: findOption
                            hovered: optionMouse.containsMouse
                            text: findOption.modelData.tooltip
                            delay: 500
                        }
                    }
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    visible: findPanel.width >= 400
                    Layout.preferredWidth: 62
                    text: root.findStatus
                    elide: Text.ElideRight
                    horizontalAlignment: Text.AlignRight
                    LayoutMirroring.enabled: false
                    font.family: Theme.proseFont
                    font.pixelSize: 11
                    font.weight: Font.Medium
                    color: root.findError.length > 0 ? Theme.danger : Theme.textMuted
                }

                IconButton {
                    Layout.alignment: Qt.AlignVCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 6
                    icon: "chevron-down"
                    iconRotation: 180
                    enabled: root.findMatches.length > 0 && root.findError.length === 0
                    tooltip: "Previous match  ·  Shift+Enter"
                    onClicked: root.findPrevious()
                }
                IconButton {
                    Layout.alignment: Qt.AlignVCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 6
                    icon: "chevron-down"
                    enabled: root.findMatches.length > 0 && root.findError.length === 0
                    tooltip: "Next match  ·  Enter"
                    onClicked: root.findNext()
                }
                IconButton {
                    Layout.alignment: Qt.AlignVCenter
                    buttonSize: 26
                    iconSize: 14
                    radius: 6
                    icon: "x"
                    tooltip: "Close find  ·  Esc"
                    onClicked: root.closeFind()
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 5

                Icon {
                    Layout.alignment: Qt.AlignVCenter
                    name: "arrow-right-left"
                    size: 14
                    color: Theme.textMuted
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.minimumWidth: 60
                    Layout.preferredHeight: 30
                    radius: 7
                    color: Theme.surfaceAlt
                    border.width: 1
                    border.color: replaceField.activeFocus ? Theme.accent : Theme.border

                    Text {
                        anchors.fill: parent
                        anchors.leftMargin: 9
                        anchors.rightMargin: 9
                        visible: replaceField.text.length === 0
                        text: "Replace"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 13
                        color: Theme.textMuted
                    }

                    TextInput {
                        id: replaceField
                        objectName: "replaceField"
                        anchors.fill: parent
                        anchors.leftMargin: 9
                        anchors.rightMargin: 9
                        verticalAlignment: TextInput.AlignVCenter
                        LayoutMirroring.enabled: false
                        horizontalAlignment: TextInput.AlignLeft
                        selectByMouse: true
                        clip: true
                        font.family: Theme.proseFont
                        font.pixelSize: 13
                        color: Theme.text
                        selectionColor: Theme.selection
                        selectedTextColor: Theme.selectionText
                        onTextEdited: {
                            root.replaceQuery = text;
                            if (root.findOpen)
                                root.refreshFind(true);
                        }
                        Keys.onPressed: function(event) {
                            if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                                root.replaceCurrent();
                                event.accepted = true;
                            } else if (event.key === Qt.Key_Escape) {
                                root.closeFind();
                                event.accepted = true;
                            }
                        }
                    }
                }

                AppButton {
                    Layout.alignment: Qt.AlignVCenter
                    label: "Replace"
                    implicitHeight: 28
                    enabled: root.findMatches.length > 0 && root.findError.length === 0
                    onClicked: root.replaceCurrent()
                }
                AppButton {
                    Layout.alignment: Qt.AlignVCenter
                    label: "Replace all"
                    implicitHeight: 28
                    enabled: root.findMatches.length > 0 && root.findError.length === 0
                    onClicked: root.replaceAll()
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        z: 30
        visible: root.spellPopupOpen || root.languagePopupOpen
        hoverEnabled: false
        onWheel: function(wheel) { wheel.accepted = true; }
        onClicked: {
            root.closeSpellPopups();
            root.focusEditor();
        }
    }

    Rectangle {
        id: spellPopup
        z: 35
        visible: root.spellPopupOpen
        x: root.spellPopupX
        y: root.spellPopupY
        width: 288
        height: spellPopupColumn.implicitHeight + 16
        radius: 10
        color: Theme.surface
        border.width: 1
        border.color: Theme.borderStrong
        clip: true

        ColumnLayout {
            id: spellPopupColumn
            anchors.fill: parent
            anchors.margins: 8
            spacing: 2

            RowLayout {
                Layout.fillWidth: true
                spacing: 6

                Text {
                    Layout.fillWidth: true
                    text: root.spellPopupWord
                    elide: Text.ElideRight
                    horizontalAlignment: Text.AlignLeft
                    LayoutMirroring.enabled: false
                    font.family: Theme.proseFont
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                    color: Theme.text
                }

                Text {
                    Layout.alignment: Qt.AlignVCenter
                    text: root.spellPopupLanguage
                    elide: Text.ElideRight
                    font.family: Theme.proseFont
                    font.pixelSize: 10
                    color: Theme.textMuted
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: Theme.border
            }

            Repeater {
                model: root.spellPopupSuggestions
                delegate: Rectangle {
                    id: suggestionRow
                    required property var modelData
                    Layout.fillWidth: true
                    Layout.preferredHeight: 28
                    radius: 6
                    color: suggestionMouse.containsMouse ? Theme.hover : "transparent"

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        anchors.leftMargin: 8
                        text: suggestionRow.modelData
                        horizontalAlignment: Text.AlignLeft
                        LayoutMirroring.enabled: false
                        font.family: Theme.proseFont
                        font.pixelSize: 12
                        color: Theme.text
                    }

                    MouseArea {
                        id: suggestionMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.applySpellSuggestion(suggestionRow.modelData)
                    }
                }
            }

            Text {
                visible: root.spellPopupSuggestions.length === 0
                Layout.fillWidth: true
                topPadding: 6
                bottomPadding: 6
                text: "No suggestions"
                horizontalAlignment: Text.AlignLeft
                LayoutMirroring.enabled: false
                font.family: Theme.proseFont
                font.pixelSize: 12
                color: Theme.textMuted
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: Theme.border
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 4

                AppButton {
                    label: "Ignore once"
                    variant: "ghost"
                    implicitHeight: 28
                    onClicked: root.ignoreSpellWord()
                }

                Item { Layout.fillWidth: true }

                AppButton {
                    label: "Add to dictionary"
                    variant: "ghost"
                    implicitHeight: 28
                    onClicked: root.addSpellWord()
                }
            }
        }
    }

    Rectangle {
        id: languagePopup
        z: 35
        visible: root.languagePopupOpen
        x: root.languagePopupX
        y: root.languagePopupY
        width: 228
        height: Math.min(320, languageColumn.implicitHeight + 16)
        radius: 10
        color: Theme.surface
        border.width: 1
        border.color: Theme.borderStrong
        clip: true

        Flickable {
            id: languageFlick
            anchors.fill: parent
            anchors.margins: 8
            clip: true
            contentWidth: width
            contentHeight: languageColumn.height
            boundsBehavior: Flickable.StopAtBounds
            flickableDirection: Flickable.VerticalFlick
            interactive: contentHeight > height
            ScrollBar.vertical: AppScrollBar {
                policy: ScrollBar.AsNeeded
            }

            Column {
                id: languageColumn
                width: languageFlick.width
                spacing: 2

                Repeater {
                    model: Editor.spellLanguages
                    delegate: Rectangle {
                        id: languageRow
                        required property var modelData
                        readonly property bool selected: App.spellLanguage === modelData.tag
                        width: languageColumn.width
                        height: 30
                        radius: 6
                        color: selected ? Theme.accentSoft
                                        : (languageMouse.containsMouse ? Theme.hover : "transparent")
                        border.width: selected ? 1 : 0
                        border.color: Theme.accentBorder

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 9
                            anchors.right: parent.right
                            anchors.rightMargin: 9
                            text: languageRow.modelData.name
                            elide: Text.ElideRight
                            horizontalAlignment: Text.AlignLeft
                            LayoutMirroring.enabled: false
                            font.family: Theme.proseFont
                            font.pixelSize: 12
                            font.weight: languageRow.selected ? Font.DemiBold : Font.Normal
                            color: languageRow.selected ? Theme.accent : Theme.text
                        }

                        MouseArea {
                            id: languageMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                App.spellLanguage = languageRow.modelData.tag;
                                root.closeSpellPopups();
                                Qt.callLater(function() { root.focusEditor(); });
                            }
                        }
                    }
                }
            }
        }
    }

    Shortcut {
        sequence: "Escape"
        enabled: root.spellPopupOpen || root.languagePopupOpen
        onActivated: {
            root.closeSpellPopups();
            root.focusEditor();
        }
    }

    Connections {
        target: scroll.contentItem
        enabled: target !== null
        function onContentYChanged() {
            if (!root.applyingScroll && !root.loading)
                root.userScrolled();
        }
    }

    Connections {
        target: App
        function onSpellCheckChanged() {
            Editor.setSpellCheck(App.spellCheck);
        }
        function onSpellLanguageChanged() {
            Editor.setSpellLanguage(App.spellLanguage);
        }
    }
}
