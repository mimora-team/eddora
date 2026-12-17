#pragma once

#include <QColor>
#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QVariantMap>

// Lightweight Markdown syntax highlighter for the QML TextArea.
class MarkdownHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    explicit MarkdownHighlighter(QTextDocument *document);

    void setPalette(const QVariantMap &palette);
    void setMonoFamily(const QString &family);
    void setBasePixelSize(int pixelSize);

protected:
    void highlightBlock(const QString &text) override;

private:
    void applyPalette();
    void highlightInline(const QString &text, int start);
    void formatRange(int start, int length, const QTextCharFormat &format);
    void setPixelSize(QTextCharFormat &format, qreal pixelSize) const;

    QVariantMap m_palette;
    QString m_monoFamily = QStringLiteral("JetBrains Mono");
    int m_basePixelSize = 15;

    QTextCharFormat m_headingMarker[6];
    QTextCharFormat m_headingText[6];
    QTextCharFormat m_quoteMarker;
    QTextCharFormat m_quoteText;
    QTextCharFormat m_fenceLine;
    QTextCharFormat m_fenceInfo;
    QTextCharFormat m_codeBlock;
    QTextCharFormat m_inlineCode;
    QTextCharFormat m_marker;
    QTextCharFormat m_syntax;
    QTextCharFormat m_bold;
    QTextCharFormat m_italic;
    QTextCharFormat m_boldItalic;
    QTextCharFormat m_strike;
    QTextCharFormat m_link;
    QTextCharFormat m_task;
};
