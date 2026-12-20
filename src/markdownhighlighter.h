#pragma once

#include <QColor>
#include <QPair>
#include <QString>
#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QVariantMap>
#include <QVector>

#include "spellchecker.h"

// Lightweight Markdown syntax highlighter for the QML TextArea.
class MarkdownHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    explicit MarkdownHighlighter(QTextDocument *document);

    void setPalette(const QVariantMap &palette);
    void setMonoFamily(const QString &family);
    void setBasePixelSize(int pixelSize);
    void setSpellCheckEnabled(bool enabled);
    bool spellCheckEnabled() const { return m_spellCheckEnabled; }
    void setSpellLanguage(const QString &tag);
    QStringList spellSuggestions(const QString &word) const;
    QString spellLanguageForWord(const QString &word) const;
    void ignoreSpellingWord(const QString &word);
    void addSpellingWord(const QString &word);
    int spellingIssueCount() const;

signals:
    void spellingCountChanged(int count);

protected:
    void highlightBlock(const QString &text) override;

private:
    void highlightBlockContent(const QString &text);
    void applyPalette();
    void highlightInline(const QString &text, int start);
    void formatRange(int start, int length, const QTextCharFormat &format);
    void protectRange(int start, int length);
    void flushFormats();
    void applySpelling(const QString &text);
    void queueSpellingCount();
    void setPixelSize(QTextCharFormat &format, qreal pixelSize) const;

    QVariantMap m_palette;
    QString m_monoFamily = QStringLiteral("JetBrains Mono");
    int m_basePixelSize = 15;
    bool m_spellCheckEnabled = true;
    bool m_blockIsCode = false;
    bool m_spellingNotifyScheduled = false;
    int m_lastSpellingCount = 0;
    SpellChecker m_spellChecker;
    QVector<QTextCharFormat> m_pendingFormats;
    QVector<QPair<int, int>> m_protectedRanges;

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
    QTextCharFormat m_spelling;
};
