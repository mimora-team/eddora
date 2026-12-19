#include "editorbridge.h"

#include "markdownhighlighter.h"

#include <QEvent>
#include <QMouseEvent>
#include <QQuickTextDocument>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextOption>
#include <QVector>

namespace {

constexpr int kCodeBlockDirectionProperty = QTextFormat::UserProperty + 1;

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

} // namespace

EditorBridge::EditorBridge(QObject *parent)
    : QObject(parent)
{
    m_directionTimer.setSingleShot(true);
    connect(&m_directionTimer, &QTimer::timeout, this, &EditorBridge::applyBlockDirections);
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
    if (m_highlighter)
        delete m_highlighter.data();
    m_document = quickDocument ? quickDocument->textDocument() : nullptr;
    if (!m_document)
        return;

    QObject *editorObject = quickDocument->parent();
    if (editorObject
            && editorObject->metaObject()->indexOfProperty("mouseSelectionMode") >= 0) {
        m_editorObject = editorObject;
        m_editorObject->installEventFilter(this);
    }

    connect(m_document, &QTextDocument::contentsChanged, this, [this]() {
        if (!m_applyingBlockFormats)
            scheduleBlockDirections();
    });

    m_highlighter = new MarkdownHighlighter(m_document);
    m_highlighter->setMonoFamily(monoFamily);
    m_highlighter->setPalette(palette);
    applyDirection();
    scheduleBlockDirections();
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
    applyBlockDirections();
}

void EditorBridge::setBasePixelSize(int pixelSize)
{
    if (m_highlighter)
        m_highlighter->setBasePixelSize(pixelSize);
}

void EditorBridge::refreshLayout()
{
    applyDirection();
    applyBlockDirections();
}

void EditorBridge::clearUndoHistory()
{
    if (m_document)
        m_document->clearUndoRedoStacks();
}

bool EditorBridge::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_editorObject) {
        if (event->type() == QEvent::MouseButtonDblClick) {
            const auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->button() == Qt::LeftButton && !m_wordSelectionOverride) {
                // Qt Quick's word-wise drag extension rejects RTL lines because
                // it compares the visual word bounds in the wrong order. Using
                // SelectWords for the duration of the double-click drag keeps
                // word selection working in both RTL and LTR paragraphs while
                // ordinary single-click drags remain character-based.
                m_wordSelectionOverride = true;
                watched->setProperty("mouseSelectionMode", 1);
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
    if (option.textDirection() != direction) {
        option.setTextDirection(direction);
        m_document->setDefaultTextOption(option);
    }
    // Existing block layouts keep the direction they were created with, so
    // invalidate them to make Qt Quick re-lay out every paragraph.
    m_document->markContentsDirty(0, m_document->characterCount());
}

void EditorBridge::scheduleBlockDirections()
{
    m_directionTimer.start();
}

void EditorBridge::applyBlockDirections()
{
    if (!m_document || m_applyingBlockFormats)
        return;

    struct Change {
        int blockNumber = 0;
        bool code = false;
        bool rtl = false;
    };
    QVector<Change> changes;
    bool inFence = false;
    QChar fenceChar;
    int fenceRun = 0;

    for (QTextBlock block = m_document->begin(); block.isValid(); block = block.next()) {
        const QString text = block.text();
        bool isCodeLine = false;
        if (inFence) {
            isCodeLine = true;
            if (isClosingFence(text, fenceChar, fenceRun))
                inFence = false;
        } else {
            QChar openChar;
            int openRun = 0;
            if (matchFenceOpen(text, openChar, openRun)) {
                isCodeLine = true;
                inFence = true;
                fenceChar = openChar;
                fenceRun = openRun;
            }
        }

        const QTextBlockFormat format = block.blockFormat();
        const bool hasMarker = format.property(kCodeBlockDirectionProperty).toBool();
        const bool desiredCode = isCodeLine;
        const bool desiredRtl = !isCodeLine && m_rtl;
        const Qt::LayoutDirection desiredDirection = desiredRtl ? Qt::RightToLeft : Qt::LeftToRight;
        // AlignAbsolute keeps the physical edge fixed regardless of paragraph
        // direction, so RTL paragraphs stay right-aligned and code stays left.
        const Qt::Alignment desiredAlignment = desiredRtl
                                                   ? (Qt::AlignRight | Qt::AlignAbsolute)
                                                   : Qt::AlignLeft;
        if (hasMarker != desiredCode
                || format.layoutDirection() != desiredDirection
                || format.alignment() != desiredAlignment) {
            changes.append({ block.blockNumber(), desiredCode, desiredRtl });
        }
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
        if (change.code) {
            format.setProperty(kCodeBlockDirectionProperty, true);
            format.setLayoutDirection(Qt::LeftToRight);
            format.setAlignment(Qt::AlignLeft);
        } else {
            format.clearProperty(kCodeBlockDirectionProperty);
            format.setLayoutDirection(change.rtl ? Qt::RightToLeft : Qt::LeftToRight);
            format.setAlignment(change.rtl ? (Qt::AlignRight | Qt::AlignAbsolute) : Qt::AlignLeft);
        }
        cursor.setPosition(block.position());
        cursor.setBlockFormat(format);
    }
    cursor.endEditBlock();
    m_applyingBlockFormats = false;
}
