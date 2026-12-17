#include "editorbridge.h"

#include "markdownhighlighter.h"

#include <QQuickTextDocument>
#include <QTextDocument>
#include <QTextOption>

EditorBridge::EditorBridge(QObject *parent)
    : QObject(parent)
{
}

void EditorBridge::attach(QQuickTextDocument *quickDocument, const QVariantMap &palette,
                          const QString &monoFamily)
{
    if (m_highlighter)
        delete m_highlighter.data();
    m_document = quickDocument ? quickDocument->textDocument() : nullptr;
    if (!m_document)
        return;

    m_highlighter = new MarkdownHighlighter(m_document);
    m_highlighter->setMonoFamily(monoFamily);
    m_highlighter->setPalette(palette);
    applyDirection();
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
}

void EditorBridge::setBasePixelSize(int pixelSize)
{
    if (m_highlighter)
        m_highlighter->setBasePixelSize(pixelSize);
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
