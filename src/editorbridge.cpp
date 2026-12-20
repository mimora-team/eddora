#include "editorbridge.h"

#include "markdownediting.h"
#include "markdownhighlighter.h"

#include <QEvent>
#include <QMouseEvent>
#include <QQuickTextDocument>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextFormat>
#include <QTextLayout>
#include <QTextOption>
#include <QVector>

#include <algorithm>

namespace {

int leadingSpaces(const QString &text)
{
    int n = 0;
    while (n < text.size() && text.at(n) == QLatin1Char(' '))
        ++n;
    return n;
}

bool matchFenceOpen(const QString &text, QChar &fenceChar, int &run)
{
    const int sp = leadingSpaces(text);
    if (sp > 3 || sp >= text.size())
        return false;
    const QChar c = text.at(sp);
    if (c != QLatin1Char('`') && c != QLatin1Char('~'))
        return false;
    int length = 1;
    while (sp + length < text.size() && text.at(sp + length) == c)
        ++length;
    if (length < 3)
        return false;
    fenceChar = c;
    run = length;
    return true;
}

bool isClosingFence(const QString &text, QChar fenceChar, int run)
{
    const int sp = leadingSpaces(text);
    if (sp > 3 || sp >= text.size())
        return false;
    int length = 0;
    while (sp + length < text.size() && text.at(sp + length) == fenceChar)
        ++length;
    if (length < run)
        return false;
    return text.mid(sp + length).trimmed().isEmpty();
}

QChar fenceCharForKind(quint8 kind)
{
    return kind == 1 ? QLatin1Char('`') : QLatin1Char('~');
}

bool isRtlLetter(QChar ch)
{
    const ushort u = ch.unicode();
    return (u >= 0x0590 && u <= 0x08FF) || (u >= 0xFB1D && u <= 0xFDFF)
           || (u >= 0xFE70 && u <= 0xFEFF);
}

bool isLatinLetter(QChar ch)
{
    const ushort u = ch.unicode();
    return (u >= 0x0041 && u <= 0x005A) || (u >= 0x0061 && u <= 0x007A)
           || (u >= 0x00C0 && u <= 0x024F);
}

bool hasRtlFirstStrong(const QString &text)
{
    for (const QChar ch : text) {
        if (isRtlLetter(ch))
            return true;
        if (isLatinLetter(ch))
            return false;
    }
    return false;
}

} // namespace

EditorBridge::EditorBridge(QObject *parent)
    : QObject(parent)
{
    m_directionTimer.setSingleShot(true);
    connect(&m_directionTimer, &QTimer::timeout, this, [this]() {
        m_directionTimer.stop();
        const bool full = m_fullDirectionRefresh;
        int from = 0;
        int to = 0;
        bool haveRange = false;
        if (!full && m_hasPendingChange) {
            from = m_pendingFrom;
            to = m_pendingTo;
            haveRange = true;
        }
        m_fullDirectionRefresh = false;
        m_hasPendingChange = false;
        if (full || !haveRange)
            applyBlockDirections(true, 0, 0);
        else
            applyBlockDirections(false, from, to);
    });
}

void EditorBridge::attach(QQuickTextDocument *quickDocument, const QVariantMap &palette,
                          const QString &monoFamily)
{
    if (m_editorObject) {
        restoreMouseSelectionMode();
        m_editorObject->removeEventFilter(this);
        m_editorObject = nullptr;
    }
    if (m_document)
        disconnect(m_document, nullptr, this, nullptr);
    if (m_highlighter) {
        disconnect(m_highlighter.data(), nullptr, this, nullptr);
        delete m_highlighter.data();
    }
    m_directionTimer.stop();
    m_document = quickDocument ? quickDocument->textDocument() : nullptr;
    m_hasPendingChange = false;
    m_fullDirectionRefresh = false;
    m_fenceStates.clear();

    if (!m_document)
        return;

    QObject *editorObject = quickDocument->parent();
    if (editorObject
            && editorObject->metaObject()->indexOfProperty("mouseSelectionMode") >= 0) {
        m_editorObject = editorObject;
        m_editorObject->installEventFilter(this);
    }

    connect(m_document, &QTextDocument::contentsChange, this,
            [this](int position, int charsRemoved, int charsAdded) {
                Q_UNUSED(charsRemoved);
                if (m_applyingBlockFormats)
                    return;
                const int end = position + charsAdded;
                if (!m_hasPendingChange) {
                    m_pendingFrom = position;
                    m_pendingTo = end;
                    m_hasPendingChange = true;
                } else {
                    m_pendingFrom = qMin(m_pendingFrom, position);
                    m_pendingTo = qMax(m_pendingTo, end);
                }
            });
    connect(m_document, &QTextDocument::contentsChanged, this, [this]() {
        if (!m_applyingBlockFormats)
            scheduleBlockDirections();
    });

    m_highlighter = new MarkdownHighlighter(m_document);
    m_highlighter->setMonoFamily(monoFamily);
    m_highlighter->setPalette(palette);
    m_highlighter->setSpellCheckEnabled(m_spellCheckEnabled);
    m_highlighter->setSpellLanguage(m_spellLanguage);
    connect(m_highlighter.data(), &MarkdownHighlighter::spellingCountChanged,
            this, [this](int count) {
                if (m_spellingCount == count)
                    return;
                m_spellingCount = count;
                emit spellingCountChanged();
            });
    if (m_spellingCount != 0) {
        m_spellingCount = 0;
        emit spellingCountChanged();
    }
    applyDirection();
    queueDirectionUpdate(true);
}

void EditorBridge::setPalette(const QVariantMap &palette)
{
    if (m_highlighter)
        m_highlighter->setPalette(palette);
}

void EditorBridge::setRtl(bool rtl)
{
    if (m_rtl == rtl)
        return;
    m_rtl = rtl;
    applyDirection();
    m_directionTimer.stop();
    m_hasPendingChange = false;
    m_fullDirectionRefresh = false;
    applyBlockDirections(true, 0, 0);
}

void EditorBridge::setBasePixelSize(int pixelSize)
{
    if (m_highlighter)
        m_highlighter->setBasePixelSize(pixelSize);
}

void EditorBridge::setSpellCheck(bool enabled)
{
    m_spellCheckEnabled = enabled;
    if (m_highlighter)
        m_highlighter->setSpellCheckEnabled(enabled);
}

void EditorBridge::setSpellLanguage(const QString &tag)
{
    const QString normalized = tag.trimmed().isEmpty() ? QStringLiteral("auto") : tag.trimmed();
    if (m_spellLanguage == normalized)
        return;
    m_spellLanguage = normalized;
    if (m_highlighter)
        m_highlighter->setSpellLanguage(normalized);
}

QVariantList EditorBridge::spellLanguages() const
{
    QVariantList list;
    QVariantMap automatic;
    automatic.insert(QStringLiteral("tag"), QStringLiteral("auto"));
    automatic.insert(QStringLiteral("name"), QStringLiteral("Detect automatically"));
    list.append(automatic);
    const QVector<SpellChecker::LanguageInfo> languages = SpellChecker::availableLanguages();
    for (const SpellChecker::LanguageInfo &language : languages) {
        QVariantMap entry;
        entry.insert(QStringLiteral("tag"), language.tag);
        entry.insert(QStringLiteral("name"), language.name);
        list.append(entry);
    }
    return list;
}

QVariantMap EditorBridge::spellingInfoAt(int position) const
{
    QVariantMap result;
    result.insert(QStringLiteral("misspelled"), false);
    if (!m_document || !m_highlighter)
        return result;
    const int maxPosition = qMax(0, m_document->characterCount() - 1);
    position = qBound(0, position, maxPosition);
    const QTextBlock block = m_document->findBlock(position);
    if (!block.isValid() || !block.layout())
        return result;
    const int local = position - block.position();
    bool underlined = false;
    const QList<QTextLayout::FormatRange> formats = block.layout()->formats();
    for (const QTextLayout::FormatRange &range : formats) {
        if (local >= range.start && local < range.start + range.length
            && range.format.boolProperty(QTextFormat::UserProperty + 1)) {
            underlined = true;
            break;
        }
    }
    if (!underlined)
        return result;

    const QString text = block.text();
    int start = qBound(0, local, text.size());
    while (start > 0 && (text.at(start - 1).isLetter() || text.at(start - 1).isMark()
                         || text.at(start - 1) == QLatin1Char('\'')
                         || text.at(start - 1) == QChar(0x2019))) {
        --start;
    }
    int end = qBound(0, local, text.size());
    while (end < text.size() && (text.at(end).isLetter() || text.at(end).isMark()
                                 || text.at(end) == QLatin1Char('\'')
                                 || text.at(end) == QChar(0x2019))) {
        ++end;
    }
    while (start < end && (text.at(start) == QLatin1Char('\'') || text.at(start) == QChar(0x2019)))
        ++start;
    while (end > start && (text.at(end - 1) == QLatin1Char('\'')
                           || text.at(end - 1) == QChar(0x2019))) {
        --end;
    }
    if (start >= end)
        return result;

    const QString word = text.mid(start, end - start);
    const QString languageTag = m_highlighter->spellLanguageForWord(word);
    result.insert(QStringLiteral("misspelled"), true);
    result.insert(QStringLiteral("word"), word);
    result.insert(QStringLiteral("start"), block.position() + start);
    result.insert(QStringLiteral("length"), end - start);
    result.insert(QStringLiteral("languageTag"), languageTag);
    result.insert(QStringLiteral("languageName"), SpellChecker::languageName(languageTag));
    result.insert(QStringLiteral("suggestions"),
                  m_highlighter->spellSuggestions(word));
    return result;
}

bool EditorBridge::replaceTextRange(int start, int length, const QString &replacement)
{
    if (!m_document || start < 0 || length < 0)
        return false;
    const int documentLength = qMax(0, m_document->characterCount() - 1);
    if (start + length > documentLength)
        return false;
    QTextCursor cursor(m_document);
    cursor.beginEditBlock();
    cursor.setPosition(start);
    cursor.setPosition(start + length, QTextCursor::KeepAnchor);
    cursor.insertText(replacement);
    cursor.endEditBlock();
    return true;
}

void EditorBridge::ignoreSpellingWord(const QString &word)
{
    if (m_highlighter)
        m_highlighter->ignoreSpellingWord(word);
}

void EditorBridge::addSpellingWord(const QString &word)
{
    if (m_highlighter)
        m_highlighter->addSpellingWord(word);
}

void EditorBridge::refreshLayout()
{
    applyDirection();
    m_directionTimer.stop();
    m_hasPendingChange = false;
    m_fullDirectionRefresh = false;
    applyBlockDirections(true, 0, 0);
}

void EditorBridge::clearUndoHistory()
{
    if (m_document)
        m_document->clearUndoRedoStacks();
}

QPoint EditorBridge::cursorLineColumn(int position) const
{
    if (!m_document)
        return QPoint(1, 1);
    const int maxPosition = qMax(0, m_document->characterCount() - 1);
    const int clamped = qBound(0, position, maxPosition);
    const QTextBlock block = m_document->findBlock(clamped);
    if (!block.isValid())
        return QPoint(1, 1);
    return QPoint(block.blockNumber() + 1, clamped - block.position() + 1);
}

int EditorBridge::positionForLine(int line) const
{
    if (!m_document || m_document->blockCount() <= 0)
        return 0;
    const int blockNumber = qBound(0, line - 1, m_document->blockCount() - 1);
    const QTextBlock block = m_document->findBlockByNumber(blockNumber);
    return block.isValid() ? block.position() : 0;
}

QVariantMap EditorBridge::listEnterAction(const QString &line, int cursorColumn) const
{
    const MarkdownEditing::ListEnterResult action =
        MarkdownEditing::listEnterAction(line, cursorColumn);
    QVariantMap result;
    result.insert(QStringLiteral("handled"), action.handled);
    result.insert(QStringLiteral("clearLine"), action.clearLine);
    result.insert(QStringLiteral("insertText"), action.insertText);
    result.insert(QStringLiteral("cursorOffset"), action.cursorOffset);
    return result;
}

QString EditorBridge::toggleTaskInLine(const QString &line) const
{
    return MarkdownEditing::toggleTaskInLine(line);
}

QVariantMap EditorBridge::findMatches(const QString &text,
                                      const QString &query,
                                      const QString &replacement,
                                      bool caseSensitive,
                                      bool wholeWord,
                                      bool regex) const
{
    MarkdownEditing::FindOptions options;
    options.caseSensitive = caseSensitive;
    options.wholeWord = wholeWord;
    options.regex = regex;
    const MarkdownEditing::FindResult result =
        MarkdownEditing::findMatches(text, query, replacement, options);
    QVariantList matches;
    matches.reserve(result.matches.size());
    for (const MarkdownEditing::FindMatch &match : result.matches) {
        QVariantMap entry;
        entry.insert(QStringLiteral("start"), match.start);
        entry.insert(QStringLiteral("length"), match.length);
        entry.insert(QStringLiteral("replacement"), match.replacement);
        matches.append(entry);
    }
    QVariantMap output;
    output.insert(QStringLiteral("matches"), matches);
    output.insert(QStringLiteral("error"), result.error);
    return output;
}

int EditorBridge::applyReplacements(const QVariantList &replacements)
{
    if (!m_document || replacements.isEmpty())
        return 0;
    const int documentLength = qMax(0, m_document->characterCount() - 1);
    struct Edit {
        int start = 0;
        int length = 0;
        QString text;
    };
    QVector<Edit> edits;
    edits.reserve(replacements.size());
    for (const QVariant &value : replacements) {
        const QVariantMap map = value.toMap();
        const int start = map.value(QStringLiteral("start")).toInt();
        const int length = map.value(QStringLiteral("length")).toInt();
        if (start < 0 || length < 0 || start + length > documentLength)
            continue;
        edits.append({ start, length, map.value(QStringLiteral("text")).toString() });
    }
    if (edits.isEmpty())
        return 0;
    std::sort(edits.begin(), edits.end(), [](const Edit &left, const Edit &right) {
        return left.start > right.start;
    });
    QTextCursor cursor(m_document);
    cursor.beginEditBlock();
    int applied = 0;
    int lastStart = documentLength + 1;
    for (const Edit &edit : edits) {
        // Skip overlapping ranges (searches are non-overlapping, but guard
        // against callers passing arbitrary ranges).
        if (edit.start + edit.length > lastStart)
            continue;
        cursor.setPosition(edit.start);
        cursor.setPosition(edit.start + edit.length, QTextCursor::KeepAnchor);
        cursor.insertText(edit.text);
        lastStart = edit.start;
        ++applied;
    }
    cursor.endEditBlock();
    return applied;
}

bool EditorBridge::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_editorObject) {
        if (event->type() == QEvent::MouseButtonDblClick) {
            const auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                // Qt Quick's word-wise drag extension rejects RTL lines because
                // it compares the visual word bounds in the wrong order. Using
                // SelectWords for the duration of the double-click drag keeps
                // word selection working in both RTL and LTR paragraphs while
                // ordinary single-click drags remain character-based.
                if (!m_wordSelectionOverride) {
                    m_wordSelectionOverride = true;
                    watched->setProperty("mouseSelectionMode", 1);
                }
            }
        } else if (event->type() == QEvent::MouseButtonRelease) {
            const auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->button() == Qt::LeftButton)
                restoreMouseSelectionMode();
        } else if (event->type() == QEvent::FocusOut) {
            restoreMouseSelectionMode();
        }
    }
    return QObject::eventFilter(watched, event);
}

void EditorBridge::restoreMouseSelectionMode()
{
    if (!m_wordSelectionOverride)
        return;
    m_wordSelectionOverride = false;
    if (m_editorObject)
        m_editorObject->setProperty("mouseSelectionMode", 0);
}

void EditorBridge::applyDirection()
{
    if (!m_document)
        return;
    QTextOption option = m_document->defaultTextOption();
    const Qt::LayoutDirection direction = m_rtl ? Qt::RightToLeft : Qt::LeftToRight;
    if (option.textDirection() == direction)
        return;
    option.setTextDirection(direction);
    m_document->setDefaultTextOption(option);
    // Existing block layouts keep the direction they were created with, so
    // invalidate them to make Qt Quick re-lay out every paragraph.
    m_document->markContentsDirty(0, m_document->characterCount());
}

void EditorBridge::scheduleBlockDirections()
{
    queueDirectionUpdate(false);
}

void EditorBridge::queueDirectionUpdate(bool full)
{
    if (full)
        m_fullDirectionRefresh = true;
    if (!m_directionTimer.isActive())
        m_directionTimer.start();
}

void EditorBridge::applyBlockDirections(bool fullRequested, int fromPosition, int toPosition)
{
    if (!m_document || m_applyingBlockFormats)
        return;

    const int blockCount = m_document->blockCount();
    if (blockCount <= 0) {
        m_fenceStates.clear();
        return;
    }

    const int documentLength = m_document->characterCount();
    const int maxPosition = qMax(0, documentLength - 1);
    int firstBlockNumber = 0;
    int lastChangedBlockNumber = blockCount - 1;
    bool full = fullRequested || m_fenceStates.isEmpty();

    if (!full) {
        const int startPos = qBound(0, fromPosition, maxPosition);
        const int endPos = qBound(0, toPosition, maxPosition);
        firstBlockNumber = m_document->findBlock(startPos).blockNumber();
        lastChangedBlockNumber = m_document->findBlock(endPos).blockNumber();
        if (firstBlockNumber > lastChangedBlockNumber)
            lastChangedBlockNumber = firstBlockNumber;
        if (firstBlockNumber >= blockCount)
            firstBlockNumber = blockCount - 1;
        if (lastChangedBlockNumber >= blockCount)
            lastChangedBlockNumber = blockCount - 1;
        if (firstBlockNumber > 0 && firstBlockNumber > m_fenceStates.size())
            full = true;
    }

    if (full) {
        firstBlockNumber = 0;
        lastChangedBlockNumber = blockCount - 1;
    }

    struct Change {
        int blockNumber = 0;
        bool rtl = false;
    };
    QVector<Change> changes;
    QVector<FenceState> updatedStates;
    updatedStates.reserve(blockCount - firstBlockNumber);

    FenceState state;
    if (firstBlockNumber > 0 && firstBlockNumber <= m_fenceStates.size())
        state = m_fenceStates.at(firstBlockNumber - 1);

    const int oldBlockCount = m_fenceStates.size();
    const int blockDelta = blockCount - oldBlockCount;
    int stopBlockNumber = blockCount - 1;
    bool stoppedEarly = false;

    for (int blockNumber = firstBlockNumber; blockNumber < blockCount; ++blockNumber) {
        const QTextBlock block = m_document->findBlockByNumber(blockNumber);
        if (!block.isValid())
            break;
        const QString text = block.text();

        bool isCodeLine = false;
        FenceState nextState;
        if (state.kind != 0) {
            isCodeLine = true;
            if (isClosingFence(text, fenceCharForKind(state.kind), state.run))
                nextState = FenceState();
            else
                nextState = state;
        } else {
            QChar fenceChar;
            int fenceRun = 0;
            if (matchFenceOpen(text, fenceChar, fenceRun)) {
                isCodeLine = true;
                nextState.kind = fenceChar == QLatin1Char('`') ? 1 : 2;
                nextState.run = fenceRun;
            }
        }

        const bool desiredRtl = !isCodeLine && m_rtl;
        const Qt::LayoutDirection desiredDirection = desiredRtl ? Qt::RightToLeft
                                                               : Qt::LeftToRight;
        const Qt::Alignment desiredAlignment = desiredRtl
                                                   ? (Qt::AlignRight | Qt::AlignAbsolute)
                                                   : Qt::AlignLeft;
        const QTextBlockFormat format = block.blockFormat();
        const Qt::Alignment currentAlignment = format.alignment();
        const Qt::LayoutDirection currentDirection = format.layoutDirection();
        // A default block format inherits the document direction, but an auto
        // block direction also follows the paragraph's first strong character.
        // Leave it untouched only when it already resolves to the desired LTR
        // direction; RTL or Arabic-first blocks need an explicit direction.
        const bool directionMatches = currentDirection == desiredDirection
                                      || (!m_rtl && desiredDirection == Qt::LeftToRight
                                          && currentDirection == Qt::LayoutDirectionAuto
                                          && !hasRtlFirstStrong(text));
        const bool alignmentMatches = desiredRtl
                                          ? currentAlignment == desiredAlignment
                                          : (currentAlignment == Qt::Alignment()
                                             || currentAlignment == desiredAlignment);
        if (!directionMatches || !alignmentMatches)
            changes.append({ blockNumber, desiredRtl });

        updatedStates.append(nextState);
        state = nextState;

        if (!full && blockNumber >= lastChangedBlockNumber) {
            const int oldIndex = blockNumber - blockDelta;
            if (oldIndex >= 0 && oldIndex < oldBlockCount
                    && m_fenceStates.at(oldIndex) == nextState) {
                stopBlockNumber = blockNumber;
                stoppedEarly = true;
                break;
            }
        }
    }

    if (full) {
        m_fenceStates = updatedStates;
        if (m_fenceStates.size() < blockCount)
            m_fenceStates.resize(blockCount);
    } else if (stoppedEarly) {
        const int tailOldStart = qMax(0, (stopBlockNumber + 1) - blockDelta);
        QVector<FenceState> rebuilt;
        rebuilt.reserve(blockCount);
        const int prefixCount = qMin(firstBlockNumber, oldBlockCount);
        if (prefixCount > 0)
            rebuilt.append(m_fenceStates.constBegin(), m_fenceStates.constBegin() + prefixCount);
        rebuilt.append(updatedStates);
        if (tailOldStart < oldBlockCount)
            rebuilt.append(m_fenceStates.constBegin() + tailOldStart, m_fenceStates.constEnd());
        if (rebuilt.size() < blockCount) {
            const FenceState last = rebuilt.isEmpty() ? FenceState() : rebuilt.constLast();
            while (rebuilt.size() < blockCount)
                rebuilt.append(last);
        } else if (rebuilt.size() > blockCount) {
            rebuilt.resize(blockCount);
        }
        m_fenceStates = rebuilt;
    } else {
        QVector<FenceState> rebuilt;
        rebuilt.reserve(blockCount);
        const int prefixCount = qMin(firstBlockNumber, oldBlockCount);
        if (prefixCount > 0)
            rebuilt.append(m_fenceStates.constBegin(), m_fenceStates.constBegin() + prefixCount);
        rebuilt.append(updatedStates);
        if (rebuilt.size() < blockCount) {
            const FenceState last = rebuilt.isEmpty() ? FenceState() : rebuilt.constLast();
            while (rebuilt.size() < blockCount)
                rebuilt.append(last);
        } else if (rebuilt.size() > blockCount) {
            rebuilt.resize(blockCount);
        }
        m_fenceStates = rebuilt;
    }

    if (changes.isEmpty())
        return;

    m_applyingBlockFormats = true;
    QTextCursor cursor(m_document);
    cursor.beginEditBlock();
    for (const Change &change : changes) {
        const QTextBlock block = m_document->findBlockByNumber(change.blockNumber);
        if (!block.isValid())
            continue;
        QTextBlockFormat format = block.blockFormat();
        if (change.rtl) {
            format.setLayoutDirection(Qt::RightToLeft);
            format.setAlignment(Qt::AlignRight | Qt::AlignAbsolute);
        } else {
            format.setLayoutDirection(Qt::LeftToRight);
            format.setAlignment(Qt::AlignLeft);
        }
        cursor.setPosition(block.position());
        cursor.setBlockFormat(format);
    }
    cursor.endEditBlock();
    m_applyingBlockFormats = false;
}
