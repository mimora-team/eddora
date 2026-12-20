#include "markdownhighlighter.h"

#include <QRegularExpression>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextFormat>
#include <QTextLayout>
#include <QTimer>

namespace {

QColor colorFrom(const QVariantMap &map, const QString &key, const QString &fallback)
{
    return QColor(map.value(key, fallback).toString());
}

int leadingSpaces(const QString &text)
{
    int n = 0;
    while (n < text.size() && text.at(n) == QLatin1Char(' '))
        ++n;
    return n;
}

bool matchFence(const QString &text, QChar &fenceChar, int &runStart, int &runLength)
{
    const int sp = leadingSpaces(text);
    if (sp > 3 || sp >= text.size())
        return false;
    const QChar c = text.at(sp);
    if (c != QLatin1Char('`') && c != QLatin1Char('~'))
        return false;
    int run = 1;
    while (sp + run < text.size() && text.at(sp + run) == c)
        ++run;
    if (run < 3)
        return false;
    fenceChar = c;
    runStart = sp;
    runLength = run;
    return true;
}

bool isClosingFence(const QString &text, QChar fenceChar)
{
    const int sp = leadingSpaces(text);
    if (sp > 3 || sp >= text.size())
        return false;
    int run = 0;
    while (sp + run < text.size() && text.at(sp + run) == fenceChar)
        ++run;
    if (run < 3)
        return false;
    return text.mid(sp + run).trimmed().isEmpty();
}

bool isThematicBreak(const QString &text)
{
    const int sp = leadingSpaces(text);
    if (sp > 3)
        return false;
    QChar marker;
    int count = 0;
    for (int i = sp; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c == QLatin1Char(' ') || c == QLatin1Char('\t'))
            continue;
        if (c != QLatin1Char('*') && c != QLatin1Char('-') && c != QLatin1Char('_'))
            return false;
        if (marker.isNull())
            marker = c;
        else if (c != marker)
            return false;
        ++count;
    }
    return count >= 3;
}

bool isEscaped(const QString &text, int index)
{
    int backslashes = 0;
    for (int i = index - 1; i >= 0 && text.at(i) == QLatin1Char('\\'); --i)
        ++backslashes;
    return backslashes % 2 == 1;
}

int findClosingRun(const QString &text, const QString &delimiter, int from)
{
    const int n = text.size();
    int pos = from;
    while (pos <= n - delimiter.size()) {
        if (text.at(pos) == QLatin1Char('\\')) {
            pos += 2;
            continue;
        }
        if (pos > from && text.mid(pos, delimiter.size()) == delimiter && !text.at(pos - 1).isSpace())
            return pos;
        ++pos;
    }
    return -1;
}

int findBacktickClose(const QString &text, int from, int run)
{
    const int n = text.size();
    int pos = from;
    while (pos < n) {
        if (text.at(pos) == QLatin1Char('`')) {
            int r = 1;
            while (pos + r < n && text.at(pos + r) == QLatin1Char('`'))
                ++r;
            if (r == run)
                return pos;
            pos += r;
        } else {
            ++pos;
        }
    }
    return -1;
}

} // namespace

MarkdownHighlighter::MarkdownHighlighter(QTextDocument *document)
    : QSyntaxHighlighter(document)
{
    applyPalette();
}

void MarkdownHighlighter::setPalette(const QVariantMap &palette)
{
    if (m_palette == palette)
        return;
    m_palette = palette;
    applyPalette();
    rehighlight();
}

void MarkdownHighlighter::setMonoFamily(const QString &family)
{
    if (family.isEmpty() || m_monoFamily == family)
        return;
    m_monoFamily = family;
    applyPalette();
    rehighlight();
}

void MarkdownHighlighter::setBasePixelSize(int pixelSize)
{
    const int clamped = qBound(10, pixelSize, 40);
    if (m_basePixelSize == clamped)
        return;
    m_basePixelSize = clamped;
    applyPalette();
    rehighlight();
}

void MarkdownHighlighter::setSpellCheckEnabled(bool enabled)
{
    if (m_spellCheckEnabled == enabled)
        return;
    m_spellCheckEnabled = enabled;
    rehighlight();
    queueSpellingCount();
}

void MarkdownHighlighter::setSpellLanguage(const QString &tag)
{
    const QString normalized = tag.trimmed().isEmpty() ? QStringLiteral("auto") : tag.trimmed();
    if (m_spellChecker.preferredLanguage().compare(normalized, Qt::CaseInsensitive) == 0)
        return;
    m_spellChecker.setPreferredLanguage(normalized);
    rehighlight();
    queueSpellingCount();
}

QStringList MarkdownHighlighter::spellSuggestions(const QString &word) const
{
    return m_spellChecker.suggestions(word, 5);
}

QString MarkdownHighlighter::spellLanguageForWord(const QString &word) const
{
    return m_spellChecker.languageForWord(word);
}

void MarkdownHighlighter::ignoreSpellingWord(const QString &word)
{
    m_spellChecker.ignoreWord(word);
    rehighlight();
    queueSpellingCount();
}

void MarkdownHighlighter::addSpellingWord(const QString &word)
{
    SpellChecker::addPersonalWord(word);
    rehighlight();
    queueSpellingCount();
}

int MarkdownHighlighter::spellingIssueCount() const
{
    if (!m_spellCheckEnabled || !document())
        return 0;
    int count = 0;
    for (QTextBlock block = document()->begin(); block.isValid(); block = block.next()) {
        const QTextLayout *layout = block.layout();
        if (!layout)
            continue;
        const QList<QTextLayout::FormatRange> ranges = layout->formats();
        for (const QTextLayout::FormatRange &range : ranges) {
            if (range.format.boolProperty(QTextFormat::UserProperty + 1))
                ++count;
        }
    }
    return count;
}

void MarkdownHighlighter::queueSpellingCount()
{
    if (m_spellingNotifyScheduled)
        return;
    m_spellingNotifyScheduled = true;
    QTimer::singleShot(0, this, [this]() {
        m_spellingNotifyScheduled = false;
        const int count = spellingIssueCount();
        if (count != m_lastSpellingCount) {
            m_lastSpellingCount = count;
            emit spellingCountChanged(count);
        }
    });
}

void MarkdownHighlighter::setPixelSize(QTextCharFormat &format, qreal pixelSize) const
{
    format.setProperty(QTextFormat::FontPixelSize, pixelSize);
}

void MarkdownHighlighter::applyPalette()
{
    const QColor heading = colorFrom(m_palette, QStringLiteral("heading"), QStringLiteral("#F3EDE5"));
    const QColor marker = colorFrom(m_palette, QStringLiteral("marker"), QStringLiteral("#F08A6A"));
    const QColor faint = colorFrom(m_palette, QStringLiteral("faint"), QStringLiteral("#77736C"));
    const QColor link = colorFrom(m_palette, QStringLiteral("link"), QStringLiteral("#5FC4BA"));
    const QColor inlineCode = colorFrom(m_palette, QStringLiteral("inlineCode"), QStringLiteral("#F0B08F"));
    const QColor inlineCodeBg = colorFrom(m_palette, QStringLiteral("inlineCodeBg"), QStringLiteral("#33261F"));
    const QColor quote = colorFrom(m_palette, QStringLiteral("quote"), QStringLiteral("#A5A097"));
    const QColor codeBlockBg = colorFrom(m_palette, QStringLiteral("codeBlockBg"), QStringLiteral("#071C2F"));
    const QColor codeBlockHeader = colorFrom(m_palette, QStringLiteral("codeBlockHeader"), QStringLiteral("#051625"));
    const QColor codeBlockText = colorFrom(m_palette, QStringLiteral("codeBlockText"), QStringLiteral("#F3F0E7"));
    const QColor codeBlockMuted = colorFrom(m_palette, QStringLiteral("codeBlockMuted"), QStringLiteral("#8FA7BA"));
    const QColor codeBlockGold = colorFrom(m_palette, QStringLiteral("codeBlockGold"), QStringLiteral("#D4AF37"));
    const QColor danger = colorFrom(m_palette, QStringLiteral("danger"), QStringLiteral("#F08A85"));

    static const qreal headingScale[6] = { 1.68, 1.42, 1.24, 1.12, 1.04, 1.0 };
    static const int headingWeight[6] = {
        QFont::Bold, QFont::Bold, QFont::DemiBold, QFont::DemiBold, QFont::Medium, QFont::Medium
    };
    for (int i = 0; i < 6; ++i) {
        const qreal px = m_basePixelSize * headingScale[i];
        m_headingText[i] = QTextCharFormat();
        m_headingText[i].setForeground(heading);
        m_headingText[i].setFontWeight(headingWeight[i]);
        setPixelSize(m_headingText[i], px);

        m_headingMarker[i] = QTextCharFormat();
        m_headingMarker[i].setForeground(marker);
        m_headingMarker[i].setFontWeight(headingWeight[i]);
        setPixelSize(m_headingMarker[i], px);
    }

    m_quoteMarker = QTextCharFormat();
    m_quoteMarker.setForeground(marker);
    m_quoteMarker.setFontWeight(QFont::Bold);

    m_quoteText = QTextCharFormat();
    m_quoteText.setForeground(quote);

    const QStringList monoFamilies = { m_monoFamily };

    m_fenceLine = QTextCharFormat();
    m_fenceLine.setForeground(codeBlockMuted);
    m_fenceLine.setBackground(QBrush(codeBlockHeader));
    m_fenceLine.setFontFamilies(monoFamilies);

    m_fenceInfo = QTextCharFormat();
    m_fenceInfo.setForeground(codeBlockGold);
    m_fenceInfo.setBackground(QBrush(codeBlockHeader));
    m_fenceInfo.setFontFamilies(monoFamilies);

    m_codeBlock = QTextCharFormat();
    m_codeBlock.setForeground(codeBlockText);
    m_codeBlock.setBackground(QBrush(codeBlockBg));
    m_codeBlock.setFontFamilies(monoFamilies);

    m_inlineCode = QTextCharFormat();
    m_inlineCode.setForeground(inlineCode);
    m_inlineCode.setBackground(QBrush(inlineCodeBg));
    m_inlineCode.setFontFamilies(monoFamilies);

    m_marker = QTextCharFormat();
    m_marker.setForeground(marker);
    m_marker.setFontWeight(QFont::DemiBold);

    m_syntax = QTextCharFormat();
    m_syntax.setForeground(faint);

    m_bold = QTextCharFormat();
    m_bold.setFontWeight(QFont::Bold);

    m_italic = QTextCharFormat();
    m_italic.setFontItalic(true);

    m_boldItalic = QTextCharFormat();
    m_boldItalic.setFontWeight(QFont::Bold);
    m_boldItalic.setFontItalic(true);

    m_strike = QTextCharFormat();
    m_strike.setFontStrikeOut(true);

    m_link = QTextCharFormat();
    m_link.setForeground(link);
    m_link.setFontUnderline(true);

    m_task = QTextCharFormat();
    m_task.setForeground(marker);
    m_task.setFontWeight(QFont::Bold);

    m_spelling = QTextCharFormat();
    m_spelling.setFontUnderline(true);
    m_spelling.setUnderlineColor(danger);
    m_spelling.setProperty(QTextFormat::UserProperty + 1, true);
}

void MarkdownHighlighter::formatRange(int start, int length, const QTextCharFormat &format)
{
    if (start < 0 || length <= 0 || m_pendingFormats.isEmpty())
        return;
    const int end = qMin(start + length, m_pendingFormats.size());
    for (int i = qMax(0, start); i < end; ++i)
        m_pendingFormats[i].merge(format);
}

void MarkdownHighlighter::protectRange(int start, int length)
{
    if (start < 0 || length <= 0)
        return;
    m_protectedRanges.append({ start, start + length });
}

void MarkdownHighlighter::flushFormats()
{
    const int n = m_pendingFormats.size();
    int i = 0;
    while (i < n) {
        const QTextCharFormat format = m_pendingFormats.at(i);
        if (format.properties().isEmpty()) {
            ++i;
            continue;
        }
        int j = i + 1;
        while (j < n && m_pendingFormats.at(j) == format)
            ++j;
        setFormat(i, j - i, format);
        i = j;
    }
}

void MarkdownHighlighter::applySpelling(const QString &text)
{
    if (!m_spellCheckEnabled || text.isEmpty())
        return;
    const QVector<SpellChecker::Issue> issues =
        m_spellChecker.findIssues(text, 0, text.size(), m_protectedRanges);
    for (const SpellChecker::Issue &issue : issues)
        formatRange(issue.start, issue.length, m_spelling);
}

void MarkdownHighlighter::highlightBlock(const QString &text)
{
    m_pendingFormats = QVector<QTextCharFormat>(text.size());
    m_protectedRanges.clear();
    m_blockIsCode = false;
    highlightBlockContent(text);
    if (!m_blockIsCode && m_spellCheckEnabled)
        applySpelling(text);
    flushFormats();
    queueSpellingCount();
}

void MarkdownHighlighter::highlightBlockContent(const QString &text)
{
    const int n = text.size();
    const int previous = previousBlockState();

    if (n == 0) {
        setCurrentBlockState(previous == 1 || previous == 2 ? previous : 0);
        return;
    }

    // Inside a fenced code block.
    if (previous == 1 || previous == 2) {
        m_blockIsCode = true;
        const QChar fenceChar = previous == 1 ? QLatin1Char('`') : QLatin1Char('~');
        if (isClosingFence(text, fenceChar)) {
            formatRange(0, n, m_fenceLine);
            setCurrentBlockState(0);
        } else {
            formatRange(0, n, m_codeBlock);
            setCurrentBlockState(previous);
        }
        return;
    }

    // Opening fence.
    {
        QChar fenceChar;
        int runStart = 0, runLength = 0;
        if (matchFence(text, fenceChar, runStart, runLength)) {
            const QString info = text.mid(runStart + runLength).trimmed();
            const bool looksLikeOpening = fenceChar != QLatin1Char('`') || !info.contains(QLatin1Char('`'));
            if (looksLikeOpening) {
                m_blockIsCode = true;
                formatRange(0, runStart + runLength, m_fenceLine);
                if (runStart + runLength < n)
                    formatRange(runStart + runLength, n - (runStart + runLength), m_fenceInfo);
                setCurrentBlockState(fenceChar == QLatin1Char('`') ? 1 : 2);
                return;
            }
        }
    }

    setCurrentBlockState(0);

    // ATX heading.
    {
        static const QRegularExpression headingRe(QStringLiteral("^( {0,3})(#{1,6})(?:[ \\t]+(.*?))?[ \\t]*$"));
        const QRegularExpressionMatch m = headingRe.match(text);
        if (m.hasMatch()) {
            const int level = qBound(1, m.capturedLength(2), 6) - 1;
            // The whole heading grows to match the preview hierarchy, while
            // the visible markdown hashes keep their gold marker color.
            formatRange(0, n, m_headingText[level]);
            formatRange(m.capturedStart(2), m.capturedLength(2), m_headingMarker[level]);
            return;
        }
    }

    // Block quote prefix(es), then inline highlight the quoted text.
    {
        int pos = 0;
        bool any = false;
        while (pos < n) {
            int sp = 0;
            while (pos + sp < n && sp < 3 && text.at(pos + sp) == QLatin1Char(' '))
                ++sp;
            if (pos + sp < n && text.at(pos + sp) == QLatin1Char('>')) {
                formatRange(pos + sp, 1, m_quoteMarker);
                pos += sp + 1;
                if (pos < n && text.at(pos) == QLatin1Char(' ')) {
                    formatRange(pos, 1, m_quoteMarker);
                    ++pos;
                }
                any = true;
            } else {
                break;
            }
        }
        if (any) {
            if (pos < n)
                formatRange(pos, n - pos, m_quoteText);
            highlightInline(text, pos);
            return;
        }
    }

    // Thematic break.
    if (isThematicBreak(text)) {
        formatRange(0, n, m_syntax);
        return;
    }

    // Setext underline (a rough approximation; only styling).
    {
        static const QRegularExpression setextRe(QStringLiteral("^ {0,3}(=+|-+)[ \\t]*$"));
        if (setextRe.match(text).hasMatch()) {
            formatRange(0, n, m_syntax);
            return;
        }
    }

    // List marker.
    {
        static const QRegularExpression listRe(QStringLiteral("^(\\s*)([-+*]|\\d{1,9}[.)])(\\s+)(.*)$"));
        const QRegularExpressionMatch m = listRe.match(text);
        if (m.hasMatch()) {
            formatRange(m.capturedStart(2), m.capturedLength(2), m_marker);
            int inlineStart = m.capturedStart(4);
            // Task list checkbox.
            static const QRegularExpression taskRe(QStringLiteral("^\\[([ xX])\\](\\s+)"));
            const QRegularExpressionMatch tm = taskRe.match(text.mid(inlineStart));
            if (tm.hasMatch()) {
                formatRange(inlineStart, tm.capturedLength(1) + 2, m_task);
                inlineStart += tm.capturedLength();
            }
            highlightInline(text, inlineStart);
            return;
        }
    }

    highlightInline(text, 0);
}

void MarkdownHighlighter::highlightInline(const QString &text, int start)
{
    const int n = text.size();
    int i = qMax(0, start);

    while (i < n) {
        const QChar c = text.at(i);

        if (c == QLatin1Char('\\')) {
            i += 2;
            continue;
        }

        if (c == QLatin1Char('`')) {
            int run = 1;
            while (i + run < n && text.at(i + run) == QLatin1Char('`'))
                ++run;
            const int close = findBacktickClose(text, i + run, run);
            formatRange(i, run, m_syntax);
            if (close >= 0) {
                formatRange(i + run, close - (i + run), m_inlineCode);
                formatRange(close, run, m_syntax);
                protectRange(i, close + run - i);
                i = close + run;
            } else {
                protectRange(i, n - i);
                i += run;
            }
            continue;
        }

        if (c == QLatin1Char('[') || (c == QLatin1Char('!') && i + 1 < n && text.at(i + 1) == QLatin1Char('['))) {
            const bool isImage = c == QLatin1Char('!');
            static const QRegularExpression linkRe(QStringLiteral("^\\[([^\\]]+)\\]\\(([^)\\s]+)(?:\\s+[\"'][^\"']*[\"'])?\\)"));
            const QString tail = text.mid(i + (isImage ? 1 : 0));
            const QRegularExpressionMatch m = linkRe.match(tail);
            if (m.hasMatch()) {
                const int base = i + (isImage ? 1 : 0);
                const int labelStart = base + m.capturedStart(1);
                const int labelLen = m.capturedLength(1);
                formatRange(base, 1, m_syntax);                    // '['
                formatRange(labelStart, labelLen, m_link);        // label
                formatRange(labelStart + labelLen, 1, m_syntax);  // ']'
                formatRange(labelStart + labelLen + 1, 1, m_syntax); // '('
                const int urlStart = base + m.capturedStart(2);
                formatRange(urlStart, m.capturedLength(2), m_link);
                protectRange(urlStart, m.capturedLength(2));
                const int total = (isImage ? 1 : 0) + m.capturedLength();
                formatRange(i + total - 1, 1, m_syntax);          // ')'
                i += total;
                continue;
            }
        }

        if (c == QLatin1Char('*') || c == QLatin1Char('_') || c == QLatin1Char('~')) {
            if (i > 0 && text.at(i - 1) == QLatin1Char('\\')) {
                ++i;
                continue;
            }

            bool matched = false;
            QStringList delims;
            if (c == QLatin1Char('*'))
                delims = { QStringLiteral("***"), QStringLiteral("**"), QStringLiteral("*") };
            else if (c == QLatin1Char('_'))
                delims = { QStringLiteral("___"), QStringLiteral("__"), QStringLiteral("_") };
            else
                delims = { QStringLiteral("~~") };

            for (const QString &delim : delims) {
                const int len = delim.size();
                if (i + len > n || text.mid(i, len) != delim)
                    continue;
                if (c == QLatin1Char('_') && i > 0 && text.at(i - 1).isLetterOrNumber())
                    continue;
                if (i + len >= n || text.at(i + len).isSpace())
                    continue;
                const int close = findClosingRun(text, delim, i + len);
                if (close < 0)
                    continue;
                if (c == QLatin1Char('_') && close + len < n && text.at(close + len).isLetterOrNumber())
                    continue;

                const int innerStart = i + len;
                const int innerLen = close - innerStart;
                formatRange(i, len, m_syntax);
                formatRange(close, len, m_syntax);
                if (delim == QLatin1String("~~"))
                    formatRange(innerStart, innerLen, m_strike);
                else if (delim == QLatin1String("***") || delim == QLatin1String("___"))
                    formatRange(innerStart, innerLen, m_boldItalic);
                else if (delim == QLatin1String("**") || delim == QLatin1String("__"))
                    formatRange(innerStart, innerLen, m_bold);
                else
                    formatRange(innerStart, innerLen, m_italic);
                i = close + len;
                matched = true;
                break;
            }
            if (matched)
                continue;
            ++i;
            continue;
        }

        ++i;
    }
}
