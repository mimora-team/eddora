#include "markdownparser.h"

#include "mermaidrenderer.h"

#include <QHash>
#include <QRegularExpression>
#include <QSet>
#include <QStringList>
#include <QUrl>
#include <QVector>
#include <algorithm>

namespace {

// ---------------------------------------------------------------------------
// Palette
// ---------------------------------------------------------------------------

struct Palette
{
    QString text;
    QString secondary;
    QString accent;
    QString accentSoft;
    QString link;
    QString inlineCode;
    QString inlineCodeBg;
    QString codeText;
    QString mono;
    QString hlKeyword;
    QString hlString;
    QString hlNumber;
    QString hlComment;
    QString hlFunction;
    QString hlTag;
    QString hlProperty;
    QString mermaidBg = QStringLiteral("#FFFDF9");
    QString mermaidFg = QStringLiteral("#0B2239");
    QString mermaidLine = QStringLiteral("#7C8B98");
    QString mermaidAccent = QStringLiteral("#B18A24");
    QString mermaidMuted = QStringLiteral("#536273");
    QString mermaidSurface = QStringLiteral("#F4F1E8");
    QString mermaidBorder = QStringLiteral("#C6BEAD");
    QString mermaidFont = QStringLiteral("Vazirmatn");
};

Palette paletteFromMap(const QVariantMap &m)
{
    Palette p;
    p.text = m.value(QStringLiteral("text"), QStringLiteral("#24221F")).toString();
    p.secondary = m.value(QStringLiteral("secondary"), QStringLiteral("#6F6A60")).toString();
    p.accent = m.value(QStringLiteral("accent"), QStringLiteral("#C65F42")).toString();
    p.accentSoft = m.value(QStringLiteral("accentSoft"), QStringLiteral("#F6E4DE")).toString();
    p.link = m.value(QStringLiteral("link"), QStringLiteral("#1F7A74")).toString();
    p.inlineCode = m.value(QStringLiteral("inlineCode"), QStringLiteral("#B5482C")).toString();
    p.inlineCodeBg = m.value(QStringLiteral("inlineCodeBg"), QStringLiteral("#F3EDE4")).toString();
    p.codeText = m.value(QStringLiteral("codeText"), QStringLiteral("#EDE9E1")).toString();
    p.mono = m.value(QStringLiteral("monoFont"), QStringLiteral("JetBrains Mono")).toString();
    p.hlKeyword = m.value(QStringLiteral("hlKeyword"), QStringLiteral("#E58AA8")).toString();
    p.hlString = m.value(QStringLiteral("hlString"), QStringLiteral("#9BD48A")).toString();
    p.hlNumber = m.value(QStringLiteral("hlNumber"), QStringLiteral("#F0B36A")).toString();
    p.hlComment = m.value(QStringLiteral("hlComment"), QStringLiteral("#85838C")).toString();
    p.hlFunction = m.value(QStringLiteral("hlFunction"), QStringLiteral("#88B8F0")).toString();
    p.hlTag = m.value(QStringLiteral("hlTag"), QStringLiteral("#E58AA8")).toString();
    p.hlProperty = m.value(QStringLiteral("hlProperty"), QStringLiteral("#F0C27A")).toString();
    p.mermaidBg = m.value(QStringLiteral("mermaidBg"), p.mermaidBg).toString();
    p.mermaidFg = m.value(QStringLiteral("mermaidFg"), p.mermaidFg).toString();
    p.mermaidLine = m.value(QStringLiteral("mermaidLine"), p.mermaidLine).toString();
    p.mermaidAccent = m.value(QStringLiteral("mermaidAccent"), p.mermaidAccent).toString();
    p.mermaidMuted = m.value(QStringLiteral("mermaidMuted"), p.mermaidMuted).toString();
    p.mermaidSurface = m.value(QStringLiteral("mermaidSurface"), p.mermaidSurface).toString();
    p.mermaidBorder = m.value(QStringLiteral("mermaidBorder"), p.mermaidBorder).toString();
    p.mermaidFont = m.value(QStringLiteral("mermaidFont"), p.mermaidFont).toString();
    return p;
}

// ---------------------------------------------------------------------------
// Small text helpers
// ---------------------------------------------------------------------------

QString escapeHtml(const QString &s)
{
    QString out;
    out.reserve(s.size() + 16);
    for (const QChar ch : s) {
        switch (ch.unicode()) {
        case '&': out += QLatin1String("&amp;"); break;
        case '<': out += QLatin1String("&lt;"); break;
        case '>': out += QLatin1String("&gt;"); break;
        case '"': out += QLatin1String("&quot;"); break;
        default: out += ch; break;
        }
    }
    return out;
}

QString escapeAttr(const QString &s)
{
    return escapeHtml(s);
}

bool isBlankLine(const QString &line)
{
    return line.trimmed().isEmpty();
}

int leadingSpaces(const QString &line)
{
    int n = 0;
    while (n < line.size() && line.at(n) == QLatin1Char(' '))
        ++n;
    return n;
}

QString expandTabs(const QString &line)
{
    if (!line.contains(QLatin1Char('\t')))
        return line;
    QString out;
    out.reserve(line.size() + 8);
    int column = 0;
    for (const QChar ch : line) {
        if (ch == QLatin1Char('\t')) {
            const int count = 4 - (column % 4);
            out += QString(count, QLatin1Char(' '));
            column += count;
        } else {
            out += ch;
            ++column;
        }
    }
    return out;
}

QString stripUpToSpaces(const QString &line, int maxSpaces)
{
    int n = 0;
    while (n < line.size() && n < maxSpaces && line.at(n) == QLatin1Char(' '))
        ++n;
    return line.mid(n);
}

bool isAsciiPunctuation(QChar ch)
{
    static const QString punct = QStringLiteral("!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~");
    return punct.contains(ch);
}

bool isAsciiAlnum(QChar ch)
{
    return (ch >= QLatin1Char('a') && ch <= QLatin1Char('z'))
        || (ch >= QLatin1Char('A') && ch <= QLatin1Char('Z'))
        || (ch >= QLatin1Char('0') && ch <= QLatin1Char('9'));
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

// Detects the base direction of a single block from the balance of RTL and
// Latin letters, falling back to the first strong directional letter on a tie.
// This keeps mixed sentences whose first word is Latin but whose body is
// Arabic in RTL, matching the document-level auto direction.
bool detectTextRtl(const QString &text)
{
    int rtlLetters = 0;
    int latinLetters = 0;
    bool firstStrongKnown = false;
    bool firstStrongRtl = false;
    for (const QChar ch : text) {
        if (isRtlLetter(ch)) {
            ++rtlLetters;
            if (!firstStrongKnown) {
                firstStrongKnown = true;
                firstStrongRtl = true;
            }
        } else if (isLatinLetter(ch)) {
            ++latinLetters;
            if (!firstStrongKnown) {
                firstStrongKnown = true;
                firstStrongRtl = false;
            }
        }
    }
    if (rtlLetters == 0 && latinLetters == 0)
        return false;
    return rtlLetters > latinLetters
           || (rtlLetters == latinLetters && firstStrongRtl);
}

// ---------------------------------------------------------------------------
// Inline rendering
// ---------------------------------------------------------------------------

class InlineRenderer
{
public:
    InlineRenderer(const Palette &palette, const QUrl &baseUrl, bool hasBaseUrl)
        : p(palette), m_baseUrl(baseUrl), m_hasBaseUrl(hasBaseUrl)
    {
    }

    QString render(const QString &source) { return parse(source, 0); }

private:
    const Palette &p;
    QUrl m_baseUrl;
    bool m_hasBaseUrl;

    static int findClosingBackticks(const QString &s, int from, int run)
    {
        const int n = s.size();
        int pos = from;
        while (pos < n) {
            if (s.at(pos) == QLatin1Char('`')) {
                int r = 1;
                while (pos + r < n && s.at(pos + r) == QLatin1Char('`'))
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

    static int findClosingDelimiter(const QString &s, const QString &delim,
                                    int from, bool wordBoundaryAfter)
    {
        const int n = s.size();
        const int len = delim.size();
        int pos = from;
        while (pos <= n - len) {
            const QChar c = s.at(pos);
            if (c == QLatin1Char('\\')) {
                pos += 2;
                continue;
            }
            if (c == QLatin1Char('`')) {
                int run = 1;
                while (pos + run < n && s.at(pos + run) == QLatin1Char('`'))
                    ++run;
                const int close = findClosingBackticks(s, pos + run, run);
                pos = (close < 0) ? pos + run : close + run;
                continue;
            }
            if (s.mid(pos, len) == delim) {
                if (pos > from && !s.at(pos - 1).isSpace()) {
                    if (wordBoundaryAfter && pos + len < n && isAsciiAlnum(s.at(pos + len))) {
                        pos += len;
                        continue;
                    }
                    return pos;
                }
            }
            ++pos;
        }
        return -1;
    }

    static int findMatchingBracket(const QString &s, int open)
    {
        int depth = 0;
        const int n = s.size();
        for (int pos = open; pos < n; ++pos) {
            const QChar c = s.at(pos);
            if (c == QLatin1Char('\\')) {
                ++pos;
                continue;
            }
            if (c == QLatin1Char('`')) {
                int run = 1;
                while (pos + run < n && s.at(pos + run) == QLatin1Char('`'))
                    ++run;
                const int close = findClosingBackticks(s, pos + run, run);
                if (close >= 0) {
                    pos = close + run - 1;
                    continue;
                }
            }
            if (c == QLatin1Char('['))
                ++depth;
            else if (c == QLatin1Char(']')) {
                --depth;
                if (depth == 0)
                    return pos;
            }
        }
        return -1;
    }

    static int findClosingParen(const QString &s, int start)
    {
        int depth = 0;
        bool inAngle = false;
        QChar quote;
        const int n = s.size();
        for (int pos = start; pos < n; ++pos) {
            const QChar c = s.at(pos);
            if (c == QLatin1Char('\\')) {
                ++pos;
                continue;
            }
            if (!quote.isNull()) {
                if (c == quote)
                    quote = QChar();
                continue;
            }
            if ((c == QLatin1Char('"') || c == QLatin1Char('\'')) && depth == 0 && pos > start) {
                quote = c;
                continue;
            }
            if (c == QLatin1Char('<')) {
                inAngle = true;
                continue;
            }
            if (c == QLatin1Char('>')) {
                inAngle = false;
                continue;
            }
            if (inAngle)
                continue;
            if (c == QLatin1Char('(')) {
                ++depth;
            } else if (c == QLatin1Char(')')) {
                if (depth == 0)
                    return pos;
                --depth;
            }
        }
        return -1;
    }

    QString sanitizeUrl(const QString &raw, bool isImage) const
    {
        QString url = raw.trimmed();
        if (url.isEmpty())
            return QString();

        // Drop surrounding angle brackets that are sometimes used in links.
        if (url.startsWith(QLatin1Char('<')) && url.endsWith(QLatin1Char('>')))
            url = url.mid(1, url.size() - 2).trimmed();

        if (url.startsWith(QLatin1Char('#')))
            return url;

        static const QRegularExpression firstDelimiter(QStringLiteral("[/?#]"));
        const int colon = url.indexOf(QLatin1Char(':'));
        const int slash = url.indexOf(firstDelimiter);
        if (colon > 0 && (slash < 0 || colon < slash)) {
            const QString scheme = url.left(colon).toLower();
            static const QSet<QString> allowed = {
                QStringLiteral("http"), QStringLiteral("https"), QStringLiteral("mailto"),
                QStringLiteral("ftp"), QStringLiteral("ftps"), QStringLiteral("tel")
            };
            if (allowed.contains(scheme))
                return url;
            return QString();
        }

        if (isImage && m_hasBaseUrl) {
            const QUrl resolved = m_baseUrl.resolved(QUrl(url));
            if (resolved.isLocalFile() || resolved.scheme() == QLatin1String("http")
                || resolved.scheme() == QLatin1String("https")) {
                return resolved.toString();
            }
        }
        return url;
    }

    int tryLink(const QString &s, int i, bool isImage, QString &out, int depth)
    {
        const int open = isImage ? i + 1 : i;
        const int close = findMatchingBracket(s, open);
        if (close < 0)
            return i;
        const int n = s.size();
        if (close + 1 >= n || s.at(close + 1) != QLatin1Char('('))
            return i;
        const int pclose = findClosingParen(s, close + 2);
        if (pclose < 0)
            return i;

        const QString inner = s.mid(close + 2, pclose - (close + 2)).trimmed();
        if (inner.isEmpty())
            return i;

        QString dest;
        if (inner.startsWith(QLatin1Char('<'))) {
            const int end = inner.indexOf(QLatin1Char('>'));
            if (end < 0)
                return i;
            dest = inner.mid(1, end - 1);
        } else {
            int pos = 0;
            int paren = 0;
            while (pos < inner.size()) {
                const QChar c = inner.at(pos);
                if (c == QLatin1Char('\\') && pos + 1 < inner.size()) {
                    pos += 2;
                    continue;
                }
                if (c == QLatin1Char('(')) {
                    ++paren;
                } else if (c == QLatin1Char(')')) {
                    if (paren == 0)
                        break;
                    --paren;
                }
                if (c.isSpace() && paren == 0)
                    break;
                ++pos;
            }
            dest = inner.left(pos);
        }
        dest.replace(QLatin1String("\\("), QLatin1String("("));
        dest.replace(QLatin1String("\\)"), QLatin1String(")"));

        const QString url = sanitizeUrl(dest, isImage);
        if (url.isEmpty())
            return i;

        const QString label = s.mid(open + 1, close - (open + 1));
        if (isImage) {
            QString alt = label;
            alt.remove(QRegularExpression(QStringLiteral("[*_`~\\[\\]]")));
            out += QStringLiteral("<img src=\"") + escapeAttr(url) + QStringLiteral("\" alt=\"")
                 + escapeAttr(alt) + QStringLiteral("\" />");
        } else {
            out += QStringLiteral("<a href=\"") + escapeAttr(url) + QStringLiteral("\">")
                 + parse(label, depth + 1) + QStringLiteral("</a>");
        }
        return pclose + 1;
    }

    QString parse(const QString &s, int depth)
    {
        if (depth > 12)
            return escapeHtml(s);

        QString out;
        out.reserve(s.size() + 32);
        const int n = s.size();
        int i = 0;

        while (i < n) {
            const QChar ch = s.at(i);

            if (ch == QLatin1Char('\\')) {
                if (i + 1 < n && s.at(i + 1) == QLatin1Char('\n')) {
                    out += QStringLiteral("<br/>");
                    i += 2;
                    continue;
                }
                if (i + 1 < n && isAsciiPunctuation(s.at(i + 1))) {
                    out += escapeHtml(QString(s.at(i + 1)));
                    i += 2;
                    continue;
                }
                out += QLatin1Char('\\');
                ++i;
                continue;
            }

            if (ch == QLatin1Char('\n')) {
                const bool hard = (i >= 2 && s.at(i - 1) == QLatin1Char(' ')
                                   && s.at(i - 2) == QLatin1Char(' '));
                out += hard ? QStringLiteral("<br/>") : QStringLiteral(" ");
                ++i;
                continue;
            }

            if (ch == QLatin1Char('`')) {
                int run = 1;
                while (i + run < n && s.at(i + run) == QLatin1Char('`'))
                    ++run;
                const int close = findClosingBackticks(s, i + run, run);
                if (close < 0) {
                    out += escapeHtml(s.mid(i, run));
                    i += run;
                    continue;
                }
                QString code = s.mid(i + run, close - (i + run));
                code.replace(QLatin1Char('\n'), QLatin1Char(' '));
                if (code.size() >= 2 && code.startsWith(QLatin1Char(' '))
                    && code.endsWith(QLatin1Char(' ')) && !code.trimmed().isEmpty()) {
                    code = code.mid(1, code.size() - 2);
                }
                out += QStringLiteral("<span style=\"font-family:'") + escapeAttr(p.mono)
                     + QStringLiteral("'; font-size:92%; color:") + p.inlineCode
                     + QStringLiteral("; background-color:") + p.inlineCodeBg + QStringLiteral(";\">")
                     + QChar(0x200E) + escapeHtml(code) + QChar(0x200E)
                     + QStringLiteral("</span>");
                i = close + run;
                continue;
            }

            if (ch == QLatin1Char('!') && i + 1 < n && s.at(i + 1) == QLatin1Char('[')) {
                const int next = tryLink(s, i, true, out, depth);
                if (next > i) {
                    i = next;
                    continue;
                }
            }

            if (ch == QLatin1Char('[')) {
                const int next = tryLink(s, i, false, out, depth);
                if (next > i) {
                    i = next;
                    continue;
                }
            }

            if (ch == QLatin1Char('<')) {
                const int gt = s.indexOf(QLatin1Char('>'), i + 1);
                if (gt > i + 1) {
                    const QString inner = s.mid(i + 1, gt - i - 1);
                    if (!inner.contains(QLatin1Char(' ')) && !inner.contains(QLatin1Char('\n'))
                        && inner.contains(QLatin1String("://"))) {
                        const QString url = sanitizeUrl(inner, false);
                        if (!url.isEmpty()) {
                            out += QStringLiteral("<a href=\"") + escapeAttr(url) + QStringLiteral("\">")
                                 + escapeHtml(inner) + QStringLiteral("</a>");
                            i = gt + 1;
                            continue;
                        }
                    }
                    static const QRegularExpression emailRe(
                        QStringLiteral("^[A-Za-z0-9.!#$%&'*+/=?^_`{|}~-]+@[A-Za-z0-9-]+(?:\\.[A-Za-z0-9-]+)+$"));
                    if (emailRe.match(inner).hasMatch()) {
                        out += QStringLiteral("<a href=\"mailto:") + escapeAttr(inner)
                             + QStringLiteral("\">") + escapeHtml(inner) + QStringLiteral("</a>");
                        i = gt + 1;
                        continue;
                    }
                }
                out += QStringLiteral("&lt;");
                ++i;
                continue;
            }

            if (ch == QLatin1Char('*') || ch == QLatin1Char('_')
                || ch == QLatin1Char('~') || ch == QLatin1Char('=')) {
                QStringList delims;
                if (ch == QLatin1Char('*'))
                    delims = { QStringLiteral("***"), QStringLiteral("**"), QStringLiteral("*") };
                else if (ch == QLatin1Char('_'))
                    delims = { QStringLiteral("___"), QStringLiteral("__"), QStringLiteral("_") };
                else if (ch == QLatin1Char('~'))
                    delims = { QStringLiteral("~~") };
                else
                    delims = { QStringLiteral("==") };

                bool matched = false;
                for (const QString &delim : delims) {
                    const int len = delim.size();
                    if (i + len > n || s.mid(i, len) != delim)
                        continue;
                    if (ch == QLatin1Char('_') && i > 0 && isAsciiAlnum(s.at(i - 1)))
                        continue;
                    if (i + len >= n || s.at(i + len).isSpace())
                        continue;
                    const int close = findClosingDelimiter(s, delim, i + len, ch == QLatin1Char('_'));
                    if (close < 0)
                        continue;
                    const QString inner = s.mid(i + len, close - (i + len));
                    if (inner.isEmpty())
                        continue;

                    const QString rendered = parse(inner, depth + 1);
                    if (delim == QLatin1String("***") || delim == QLatin1String("___"))
                        out += QStringLiteral("<b><i>") + rendered + QStringLiteral("</i></b>");
                    else if (delim == QLatin1String("**") || delim == QLatin1String("__"))
                        out += QStringLiteral("<b>") + rendered + QStringLiteral("</b>");
                    else if (delim == QLatin1String("~~"))
                        out += QStringLiteral("<s>") + rendered + QStringLiteral("</s>");
                    else if (delim == QLatin1String("=="))
                        out += QStringLiteral("<span style=\"background-color:") + p.accentSoft
                             + QStringLiteral(";\">") + rendered + QStringLiteral("</span>");
                    else
                        out += QStringLiteral("<i>") + rendered + QStringLiteral("</i>");

                    i = close + len;
                    matched = true;
                    break;
                }
                if (matched)
                    continue;

                // A '=' that is not part of "==" is plain text. Consume a single '='
                // here so it never falls into an unterminated scan.
                out += escapeHtml(QString(ch));
                ++i;
                continue;
            }

            // Plain text chunk.
            int j = i;
            while (j < n) {
                const QChar c = s.at(j);
                if (c == QLatin1Char('\\') || c == QLatin1Char('`') || c == QLatin1Char('\n')
                    || c == QLatin1Char('<') || c == QLatin1Char('*') || c == QLatin1Char('_')
                    || c == QLatin1Char('~') || c == QLatin1Char('=')) {
                    break;
                }
                if (c == QLatin1Char('[')
                    || (c == QLatin1Char('!') && j + 1 < n && s.at(j + 1) == QLatin1Char('['))) {
                    break;
                }
                ++j;
            }
            if (j == i) {
                out += escapeHtml(QString(s.at(i)));
                ++i;
            } else {
                out += escapeHtml(s.mid(i, j - i));
                i = j;
            }
        }

        return out;
    }
};

// ---------------------------------------------------------------------------
// Block parser
// ---------------------------------------------------------------------------

bool matchFenceOpen(const QString &line, int &indent, QChar &ch, int &run, QString &info)
{
    int sp = 0;
    while (sp < line.size() && line.at(sp) == QLatin1Char(' '))
        ++sp;
    if (sp > 3 || sp >= line.size())
        return false;
    const QChar c = line.at(sp);
    if (c != QLatin1Char('`') && c != QLatin1Char('~'))
        return false;
    int r = 1;
    while (sp + r < line.size() && line.at(sp + r) == c)
        ++r;
    if (r < 3)
        return false;
    info = line.mid(sp + r).trimmed();
    if (c == QLatin1Char('`') && info.contains(QLatin1Char('`')))
        return false;
    indent = sp;
    ch = c;
    run = r;
    return true;
}

bool isFenceClose(const QString &line, QChar ch, int run)
{
    const int sp = leadingSpaces(line);
    if (sp > 3)
        return false;
    int r = 0;
    while (sp + r < line.size() && line.at(sp + r) == ch)
        ++r;
    if (r < run)
        return false;
    return line.mid(sp + r).trimmed().isEmpty();
}

bool matchAtxHeading(const QString &line, int &level, QString &content)
{
    static const QRegularExpression re(QStringLiteral("^( {0,3})(#{1,6})(?:[ \\t]+(.*?))?[ \\t]*$"));
    const QRegularExpressionMatch m = re.match(line);
    if (!m.hasMatch())
        return false;
    level = m.captured(2).size();
    content = m.captured(3);
    static const QRegularExpression trailing(QStringLiteral("(?:[ \\t]+#+)[ \\t]*$"));
    content.remove(trailing);
    return true;
}

int setextHeadingLevel(const QString &line)
{
    int sp = 0;
    while (sp < line.size() && line.at(sp) == QLatin1Char(' '))
        ++sp;
    if (sp > 3 || sp >= line.size())
        return 0;
    const QChar c = line.at(sp);
    if (c != QLatin1Char('=') && c != QLatin1Char('-'))
        return 0;
    int j = sp;
    while (j < line.size() && line.at(j) == c)
        ++j;
    while (j < line.size() && (line.at(j) == QLatin1Char(' ') || line.at(j) == QLatin1Char('\t')))
        ++j;
    if (j != line.size())
        return 0;
    return c == QLatin1Char('=') ? 1 : 2;
}

bool isThematicBreak(const QString &line)
{
    const int sp = leadingSpaces(line);
    if (sp > 3)
        return false;
    QChar marker;
    int count = 0;
    for (int i = sp; i < line.size(); ++i) {
        const QChar c = line.at(i);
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

bool matchListMarker(const QString &line, int &indent, bool &ordered, int &number, QString &rest)
{
    const int n = line.size();
    const int sp = leadingSpaces(line);
    if (sp >= n)
        return false;

    // Make sure a thematic break is not mistaken for a list item.
    if (isThematicBreak(line))
        return false;

    const QChar c = line.at(sp);
    if (c == QLatin1Char('-') || c == QLatin1Char('+') || c == QLatin1Char('*')) {
        if (sp + 1 < n && line.at(sp + 1) != QLatin1Char(' '))
            return false;
        int j = sp + 1;
        while (j < n && line.at(j) == QLatin1Char(' '))
            ++j;
        indent = sp;
        ordered = false;
        number = 0;
        rest = line.mid(j);
        return true;
    }

    if (c >= QLatin1Char('0') && c <= QLatin1Char('9')) {
        int j = sp;
        while (j < n && line.at(j) >= QLatin1Char('0') && line.at(j) <= QLatin1Char('9')
               && j - sp < 9) {
            ++j;
        }
        if (j < n && (line.at(j) == QLatin1Char('.') || line.at(j) == QLatin1Char(')'))) {
            if (j + 1 == n || line.at(j + 1) == QLatin1Char(' ')) {
                int k = j + 1;
                while (k < n && line.at(k) == QLatin1Char(' '))
                    ++k;
                indent = sp;
                ordered = true;
                number = line.mid(sp, j - sp).toInt();
                rest = line.mid(k);
                return true;
            }
        }
    }
    return false;
}

QStringList splitTableRow(const QString &line)
{
    QString text = line.trimmed();
    if (text.startsWith(QLatin1Char('|')))
        text.remove(0, 1);
    // Remove one trailing pipe when it is not escaped.
    if (text.endsWith(QLatin1Char('|'))) {
        int backslashes = 0;
        for (int k = text.size() - 2; k >= 0 && text.at(k) == QLatin1Char('\\'); --k)
            ++backslashes;
        if (backslashes % 2 == 0)
            text.chop(1);
    }

    QStringList cells;
    QString current;
    int i = 0;
    const int n = text.size();
    while (i < n) {
        const QChar c = text.at(i);
        if (c == QLatin1Char('\\') && i + 1 < n) {
            if (text.at(i + 1) == QLatin1Char('|'))
                current += QLatin1Char('|');
            else {
                current += c;
                current += text.at(i + 1);
            }
            i += 2;
            continue;
        }
        if (c == QLatin1Char('`')) {
            int run = 1;
            while (i + run < n && text.at(i + run) == QLatin1Char('`'))
                ++run;
            // Copy the whole code span so pipes inside it are not separators.
            int close = -1;
            int p = i + run;
            while (p < n) {
                if (text.at(p) == QLatin1Char('`')) {
                    int r = 1;
                    while (p + r < n && text.at(p + r) == QLatin1Char('`'))
                        ++r;
                    if (r == run) {
                        close = p;
                        break;
                    }
                    p += r;
                } else {
                    ++p;
                }
            }
            if (close >= 0) {
                current += text.mid(i, close + run - i);
                i = close + run;
                continue;
            }
            current += text.mid(i, run);
            i += run;
            continue;
        }
        if (c == QLatin1Char('|')) {
            cells.append(current.trimmed());
            current.clear();
            ++i;
            continue;
        }
        current += c;
        ++i;
    }
    cells.append(current.trimmed());
    return cells;
}

bool parseTableDelimiter(const QString &line, QVector<QString> &aligns)
{
    if (!line.contains(QLatin1Char('-')))
        return false;
    const QStringList cells = splitTableRow(line);
    if (cells.isEmpty())
        return false;
    static const QRegularExpression cellRe(QStringLiteral("^:?-+:?$"));
    aligns.clear();
    for (const QString &cell : cells) {
        if (!cellRe.match(cell).hasMatch())
            return false;
        const bool left = cell.startsWith(QLatin1Char(':'));
        const bool right = cell.endsWith(QLatin1Char(':'));
        if (left && right)
            aligns.append(QStringLiteral("center"));
        else if (left)
            aligns.append(QStringLiteral("left"));
        else if (right)
            aligns.append(QStringLiteral("right"));
        else
            aligns.append(QStringLiteral("start"));
    }
    return true;
}

class BlockParser
{
public:
    BlockParser(const Palette &palette, const QUrl &baseUrl, bool hasBaseUrl)
        : p(palette), m_inline(palette, baseUrl, hasBaseUrl), m_baseUrl(baseUrl), m_hasBaseUrl(hasBaseUrl)
    {
    }

    QVariantList parse(const QString &markdown)
    {
        QString normalized = markdown;
        normalized.replace(QLatin1String("\r\n"), QLatin1String("\n"));
        normalized.replace(QLatin1Char('\r'), QLatin1Char('\n'));
        QStringList lines = normalized.split(QLatin1Char('\n'));
        for (QString &line : lines)
            line = expandTabs(line);
        return parseBlocks(lines, 0);
    }

private:
    Palette p;
    InlineRenderer m_inline;
    QUrl m_baseUrl;
    bool m_hasBaseUrl;

    QVariantMap imageBlockOrEmpty(const QString &paragraphRaw)
    {
        // Only a paragraph that consists solely of one image is treated as an image block.
        if (paragraphRaw.contains(QLatin1Char('\n')))
            return QVariantMap();
        static const QRegularExpression re(
            QStringLiteral("^\\s*!\\[([^\\]]*)\\]\\(\\s*(?:<([^>]+)>|([^\\s)]+))(?:\\s+[\"']([^\"']*)[\"'])?\\s*\\)\\s*$"));
        const QRegularExpressionMatch m = re.match(paragraphRaw);
        if (!m.hasMatch())
            return QVariantMap();
        QString dest = m.captured(2);
        if (dest.isEmpty())
            dest = m.captured(3);
        const QString url = resolveImageUrl(dest);
        if (url.isEmpty())
            return QVariantMap();
        QVariantMap block;
        block.insert(QStringLiteral("type"), QStringLiteral("image"));
        block.insert(QStringLiteral("url"), url);
        block.insert(QStringLiteral("alt"), m.captured(1));
        block.insert(QStringLiteral("title"), m.captured(4));
        block.insert(QStringLiteral("rtl"), false);
        return block;
    }

    QString resolveImageUrl(const QString &raw) const
    {
        QString url = raw.trimmed();
        if (url.isEmpty())
            return QString();
        static const QRegularExpression firstDelimiter(QStringLiteral("[/?#]"));
        const int colon = url.indexOf(QLatin1Char(':'));
        const int slash = url.indexOf(firstDelimiter);
        if (colon > 0 && (slash < 0 || colon < slash)) {
            const QString scheme = url.left(colon).toLower();
            if (scheme == QLatin1String("http") || scheme == QLatin1String("https"))
                return url;
            return QString();
        }
        if (m_hasBaseUrl) {
            const QUrl resolved = m_baseUrl.resolved(QUrl(url));
            if (resolved.isLocalFile() || resolved.scheme() == QLatin1String("http")
                || resolved.scheme() == QLatin1String("https"))
                return resolved.toString();
        }
        return QString();
    }

    bool startsBlock(const QStringList &lines, int i, bool includeList) const
    {
        const QString &line = lines.at(i);
        if (isBlankLine(line))
            return true;
        int indent = 0, run = 0, level = 0, number = 0;
        QChar fenceChar;
        QString info, content, rest;
        bool ordered = false;
        if (matchFenceOpen(line, indent, fenceChar, run, info))
            return true;
        if (matchAtxHeading(line, level, content))
            return true;
        if (isThematicBreak(line))
            return true;
        const int sp = leadingSpaces(line);
        if (sp <= 3 && line.mid(sp).startsWith(QLatin1Char('>')))
            return true;
        if (includeList && matchListMarker(line, indent, ordered, number, rest))
            return true;
        return false;
    }

    QVariantMap parseCodeBlock(const QStringList &lines, int &i, int depth)
    {
        Q_UNUSED(depth)
        const int n = lines.size();
        int indent = 0, run = 0;
        QChar fenceChar;
        QString info;
        matchFenceOpen(lines.at(i), indent, fenceChar, run, info);
        static const QRegularExpression wsRe(QStringLiteral("\\s+"));
        const QString lang = info.split(wsRe, Qt::SkipEmptyParts).value(0).toLower();
        ++i;
        QStringList codeLines;
        while (i < n) {
            if (isFenceClose(lines.at(i), fenceChar, run)) {
                ++i;
                break;
            }
            codeLines.append(stripUpToSpaces(lines.at(i), indent));
            ++i;
        }
        QString code = codeLines.join(QLatin1Char('\n'));
        if (code.endsWith(QLatin1Char('\n')))
            code.chop(1);

        if (lang == QLatin1String("mermaid")) {
            QVariantMap theme;
            theme.insert(QStringLiteral("mermaidBg"), p.mermaidBg);
            theme.insert(QStringLiteral("mermaidFg"), p.mermaidFg);
            theme.insert(QStringLiteral("mermaidLine"), p.mermaidLine);
            theme.insert(QStringLiteral("mermaidAccent"), p.mermaidAccent);
            theme.insert(QStringLiteral("mermaidMuted"), p.mermaidMuted);
            theme.insert(QStringLiteral("mermaidSurface"), p.mermaidSurface);
            theme.insert(QStringLiteral("mermaidBorder"), p.mermaidBorder);
            theme.insert(QStringLiteral("mermaidFont"), p.mermaidFont);
            const MermaidRenderResult rendered = MermaidRenderer::render(code, theme);
            QVariantMap block;
            block.insert(QStringLiteral("type"), QStringLiteral("mermaid"));
            block.insert(QStringLiteral("lang"), lang);
            block.insert(QStringLiteral("code"), code);
            block.insert(QStringLiteral("html"), highlightCodeHtml(code, lang));
            block.insert(QStringLiteral("rtl"), false);
            block.insert(QStringLiteral("svg"), rendered.svg);
            block.insert(QStringLiteral("error"), rendered.error);
            block.insert(QStringLiteral("svgWidth"), rendered.width);
            block.insert(QStringLiteral("svgHeight"), rendered.height);
            if (!rendered.svg.isEmpty()) {
                block.insert(QStringLiteral("svgUrl"),
                             QStringLiteral("data:image/svg+xml;base64,%1")
                                 .arg(QString::fromLatin1(rendered.svg.toUtf8().toBase64())));
            }
            return block;
        }

        QVariantMap block;
        block.insert(QStringLiteral("type"), QStringLiteral("code"));
        block.insert(QStringLiteral("lang"), lang);
        block.insert(QStringLiteral("code"), code);
        block.insert(QStringLiteral("html"), highlightCodeHtml(code, lang));
        block.insert(QStringLiteral("rtl"), false);
        return block;
    }

    QVariantList parseBlocks(const QStringList &lines, int depth, int baseLine = 0)
    {
        QVariantList blocks;
        if (depth > 16)
            return blocks;
        const int n = lines.size();
        int i = 0;

        while (i < n) {
            const QString &line = lines.at(i);
            const int startLine = i;
            auto appendBlock = [&](QVariantMap block) {
                if (depth == 0)
                    block.insert(QStringLiteral("line"), startLine);
                blocks.append(block);
            };

            if (isBlankLine(line)) {
                ++i;
                continue;
            }

            // Fenced code block.
            {
                int indent = 0, run = 0;
                QChar fenceChar;
                QString info;
                if (matchFenceOpen(line, indent, fenceChar, run, info)) {
                    appendBlock(parseCodeBlock(lines, i, depth));
                    continue;
                }
            }

            // ATX heading.
            {
                int level = 0;
                QString content;
                if (matchAtxHeading(line, level, content)) {
                    QVariantMap block;
                    block.insert(QStringLiteral("type"), QStringLiteral("heading"));
                    block.insert(QStringLiteral("level"), level);
                    block.insert(QStringLiteral("html"), m_inline.render(content.trimmed()));
                    block.insert(QStringLiteral("rtl"), detectTextRtl(content));
                    appendBlock(block);
                    ++i;
                    continue;
                }
            }

            // Thematic break.
            if (isThematicBreak(line)) {
                QVariantMap block;
                block.insert(QStringLiteral("type"), QStringLiteral("hr"));
                appendBlock(block);
                ++i;
                continue;
            }

            // Block quote.
            {
                int sp = leadingSpaces(line);
                if (sp <= 3 && line.mid(sp).startsWith(QLatin1Char('>'))) {
                    QStringList quoteLines;
                    while (i < n) {
                        const QString &ql = lines.at(i);
                        const int qsp = leadingSpaces(ql);
                        if (qsp <= 3 && ql.mid(qsp).startsWith(QLatin1Char('>'))) {
                            QString stripped = ql.mid(qsp + 1);
                            if (stripped.startsWith(QLatin1Char(' ')))
                                stripped.remove(0, 1);
                            quoteLines.append(stripped);
                            ++i;
                            continue;
                        }
                        if (isBlankLine(ql)) {
                            int j = i;
                            while (j < n && isBlankLine(lines.at(j)))
                                ++j;
                            if (j < n) {
                                const int nsp = leadingSpaces(lines.at(j));
                                if (nsp <= 3 && lines.at(j).mid(nsp).startsWith(QLatin1Char('>'))) {
                                    while (i < j) {
                                        quoteLines.append(QString());
                                        ++i;
                                    }
                                    continue;
                                }
                            }
                        }
                        break;
                    }
                    QVariantMap block;
                    block.insert(QStringLiteral("type"), QStringLiteral("quote"));
                    block.insert(QStringLiteral("blocks"),
                                 parseBlocks(quoteLines, depth + 1, baseLine + startLine));
                    block.insert(QStringLiteral("rtl"), detectTextRtl(quoteLines.join(QLatin1Char('\n'))));
                    appendBlock(block);
                    continue;
                }
            }

            // Indented code block.
            {
                const int sp = leadingSpaces(line);
                if (sp >= 4) {
                    QStringList codeLines;
                    while (i < n) {
                        if (isBlankLine(lines.at(i))) {
                            codeLines.append(QString());
                            ++i;
                            continue;
                        }
                        if (leadingSpaces(lines.at(i)) < 4)
                            break;
                        codeLines.append(lines.at(i).mid(4));
                        ++i;
                    }
                    while (!codeLines.isEmpty() && codeLines.last().trimmed().isEmpty())
                        codeLines.removeLast();
                    const QString code = codeLines.join(QLatin1Char('\n'));
                    QVariantMap block;
                    block.insert(QStringLiteral("type"), QStringLiteral("code"));
                    block.insert(QStringLiteral("lang"), QString());
                    block.insert(QStringLiteral("code"), code);
                    block.insert(QStringLiteral("html"), highlightCodeHtml(code, QString()));
                    block.insert(QStringLiteral("rtl"), false);
                    appendBlock(block);
                    continue;
                }
            }

            // Lists.
            {
                int indent = 0, number = 0;
                bool ordered = false;
                QString rest;
                if (matchListMarker(line, indent, ordered, number, rest)) {
                    QVariantList items = parseList(lines, i, depth, baseLine);
                    if (!items.isEmpty()) {
                        QVariantMap block;
                        block.insert(QStringLiteral("type"), QStringLiteral("list"));
                        block.insert(QStringLiteral("items"), items);
                        block.insert(QStringLiteral("rtl"), items.first().toMap().value(QStringLiteral("rtl")).toBool());
                        appendBlock(block);
                        continue;
                    }
                }
            }

            // Table.
            if (i + 1 < n && line.contains(QLatin1Char('|'))
                && lines.at(i + 1).contains(QLatin1Char('|'))) {
                QVector<QString> aligns;
                if (parseTableDelimiter(lines.at(i + 1), aligns)) {
                    const QStringList headerCells = splitTableRow(line);
                    if (headerCells.size() == aligns.size() && !headerCells.isEmpty()) {
                        QVariantMap block = parseTable(lines, i, headerCells, aligns, depth);
                        appendBlock(block);
                        continue;
                    }
                }
            }

            // Setext heading.
            if (i + 1 < n && setextHeadingLevel(lines.at(i + 1)) > 0
                && !startsBlock(lines, i, true)) {
                const int level = setextHeadingLevel(lines.at(i + 1));
                QVariantMap block;
                block.insert(QStringLiteral("type"), QStringLiteral("heading"));
                block.insert(QStringLiteral("level"), level);
                block.insert(QStringLiteral("html"), m_inline.render(line.trimmed()));
                block.insert(QStringLiteral("rtl"), detectTextRtl(line));
                appendBlock(block);
                i += 2;
                continue;
            }

            // Paragraph.
            {
                QStringList paraLines;
                paraLines.append(line);
                ++i;
                while (i < n && !isBlankLine(lines.at(i)) && !startsBlock(lines, i, true)) {
                    // A setext underline belongs to the current paragraph's last line.
                    if (setextHeadingLevel(lines.at(i)) > 0) {
                        break;
                    }
                    paraLines.append(lines.at(i));
                    ++i;
                }
                const QString raw = paraLines.join(QLatin1Char('\n'));
                const QVariantMap image = imageBlockOrEmpty(raw);
                if (!image.isEmpty()) {
                    appendBlock(image);
                } else {
                    QVariantMap block;
                    block.insert(QStringLiteral("type"), QStringLiteral("paragraph"));
                    block.insert(QStringLiteral("html"), m_inline.render(raw));
                    block.insert(QStringLiteral("rtl"), detectTextRtl(raw));
                    appendBlock(block);
                }
                continue;
            }
        }

        return blocks;
    }

    QVariantList parseList(const QStringList &lines, int &i, int depth, int baseLine)
    {
        Q_UNUSED(depth)
        struct RawItem {
            int indent = 0;
            int sourceLine = -1;
            bool ordered = false;
            int number = 0;
            QStringList lines;
            bool task = false;
            bool checked = false;
        };

        const int n = lines.size();
        QVector<RawItem> raws;

        while (i < n) {
            const QString &line = lines.at(i);
            if (isBlankLine(line)) {
                int j = i;
                while (j < n && isBlankLine(lines.at(j)))
                    ++j;
                if (j >= n) {
                    i = j;
                    break;
                }
                int nextIndent = 0, nextNumber = 0;
                bool nextOrdered = false;
                QString nextRest;
                const bool nextIsMarker = matchListMarker(lines.at(j), nextIndent, nextOrdered,
                                                          nextNumber, nextRest);
                const int nextLead = leadingSpaces(lines.at(j));
                if (nextIsMarker || nextLead >= 2) {
                    i = j;
                    continue;
                }
                i = j;
                break;
            }

            if (isThematicBreak(line))
                break;

            int indent = 0, number = 0;
            bool ordered = false;
            QString rest;
            if (matchListMarker(line, indent, ordered, number, rest)) {
                // A different top-level list kind starts a new list block
                // (e.g. an unordered list followed by an ordered one).
                if (!raws.isEmpty() && indent == raws.first().indent
                    && ordered != raws.first().ordered) {
                    break;
                }
                RawItem item;
                item.indent = indent;
                item.sourceLine = baseLine + i;
                item.ordered = ordered;
                item.number = number;
                item.lines.append(rest);
                raws.append(item);
                ++i;
                continue;
            }

            if (raws.isEmpty())
                break;
            RawItem &cur = raws.last();
            const int lead = leadingSpaces(line);
            if (lead >= cur.indent + 2) {
                // Continuation content belonging to the current item.
                cur.lines.append(line.mid(std::min(lead, cur.indent + 2)));
                ++i;
                continue;
            }
            if (lead == 0 && !startsBlock(lines, i, false)) {
                // Lazy continuation line.
                cur.lines.append(line.trimmed());
                ++i;
                continue;
            }
            break;
        }

        QVector<int> levelIndents;
        QHash<int, int> orderedCounter;
        QHash<int, bool> prevOrdered;
        QVariantList result;

        for (RawItem &raw : raws) {
            if (levelIndents.isEmpty()) {
                levelIndents.append(raw.indent);
            } else if (raw.indent > levelIndents.last() + 1) {
                levelIndents.append(raw.indent);
            } else {
                while (levelIndents.size() > 1 && raw.indent < levelIndents.last() - 1)
                    levelIndents.removeLast();
                if (raw.indent > levelIndents.last() + 1)
                    levelIndents.append(raw.indent);
            }
            const int level = levelIndents.size() - 1;

            // Task list marker.
            if (!raw.lines.isEmpty()) {
                static const QRegularExpression taskRe(QStringLiteral("^\\[([ xX])\\]\\s+(.*)$"));
                const QRegularExpressionMatch m = taskRe.match(raw.lines.first());
                if (m.hasMatch()) {
                    raw.task = true;
                    raw.checked = m.captured(1).compare(QLatin1String(" "), Qt::CaseInsensitive) != 0
                                  && m.captured(1) != QLatin1String(" ");
                    raw.lines[0] = m.captured(2);
                }
            }

            QString marker;
            if (raw.task) {
                marker.clear();
            } else if (raw.ordered) {
                int num = raw.number;
                if (prevOrdered.value(level, false) && orderedCounter.contains(level))
                    num = orderedCounter.value(level) + 1;
                orderedCounter.insert(level, num);
                prevOrdered.insert(level, true);
                marker = QString::number(num) + QLatin1Char('.');
            } else {
                prevOrdered.insert(level, false);
                orderedCounter.remove(level);
                static const QChar bullets[] = { QChar(0x2022), QChar(0x25E6), QChar(0x25AA) };
                marker = QString(bullets[level % 3]);
            }

            QVariantMap item;
            item.insert(QStringLiteral("level"), level);
            item.insert(QStringLiteral("line"), raw.sourceLine);
            item.insert(QStringLiteral("ordered"), raw.ordered);
            item.insert(QStringLiteral("marker"), marker);
            item.insert(QStringLiteral("task"), raw.task);
            item.insert(QStringLiteral("checked"), raw.checked);
            const QString itemText = raw.lines.join(QLatin1Char('\n'));
            item.insert(QStringLiteral("html"), m_inline.render(itemText));
            item.insert(QStringLiteral("rtl"), detectTextRtl(itemText));
            result.append(item);
        }
        return result;
    }

    QVariantMap parseTable(const QStringList &lines, int &i, const QStringList &headerCells,
                           const QVector<QString> &aligns, int depth)
    {
        Q_UNUSED(depth)
        const int n = lines.size();
        const int cols = headerCells.size();
        QVector<QStringList> rawRows;

        int j = i + 2;
        while (j < n) {
            const QString &rowLine = lines.at(j);
            if (isBlankLine(rowLine) || !rowLine.contains(QLatin1Char('|')))
                break;
            int indent = 0, number = 0;
            bool ordered = false;
            QString rest, info, content;
            QChar fc;
            int run = 0, level = 0;
            if (matchFenceOpen(rowLine, indent, fc, run, info) || matchAtxHeading(rowLine, level, content)
                || isThematicBreak(rowLine) || matchListMarker(rowLine, indent, ordered, number, rest)) {
                break;
            }
            const int sp = leadingSpaces(rowLine);
            if (sp <= 3 && rowLine.mid(sp).startsWith(QLatin1Char('>')))
                break;
            QStringList cells = splitTableRow(rowLine);
            while (cells.size() < cols)
                cells.append(QString());
            if (cells.size() > cols)
                cells = cells.mid(0, cols);
            rawRows.append(cells);
            ++j;
        }

        auto plainLength = [](const QString &s) {
            QString t = s;
            t.remove(QRegularExpression(QStringLiteral("[*_`~\\[\\]()#>]")));
            return int(t.trimmed().size());
        };

        QVector<int> maxLen(cols, 4);
        for (int c = 0; c < cols; ++c) {
            maxLen[c] = std::max(maxLen[c], plainLength(headerCells.at(c)));
            for (const QStringList &row : rawRows)
                maxLen[c] = std::max(maxLen[c], plainLength(row.at(c)));
        }
        double total = 0.0;
        QVector<double> rawWeights(cols);
        for (int c = 0; c < cols; ++c) {
            rawWeights[c] = double(std::clamp(maxLen[c], 4, 34)) + 2.0;
            total += rawWeights[c];
        }

        QVariantList headers;
        for (const QString &cell : headerCells)
            headers.append(m_inline.render(cell));

        QVariantList rows;
        for (const QStringList &row : rawRows) {
            QVariantList cells;
            for (const QString &cell : row)
                cells.append(m_inline.render(cell));
            // Each row is wrapped in a map so QML sees a list of objects instead
            // of a nested array (which Repeater treats inconsistently).
            QVariantMap rowObject;
            rowObject.insert(QStringLiteral("cells"), cells);
            rows.append(rowObject);
        }

        QVariantList alignsList;
        for (const QString &a : aligns)
            alignsList.append(a);
        QVariantList weights;
        for (int c = 0; c < cols; ++c)
            weights.append(rawWeights[c] / total);

        QString tableText = headerCells.join(QLatin1Char(' '));
        for (const QStringList &row : rawRows)
            tableText += QLatin1Char(' ') + row.join(QLatin1Char(' '));

        QVariantMap block;
        block.insert(QStringLiteral("type"), QStringLiteral("table"));
        block.insert(QStringLiteral("headers"), headers);
        block.insert(QStringLiteral("rows"), rows);
        block.insert(QStringLiteral("aligns"), alignsList);
        block.insert(QStringLiteral("weights"), weights);
        block.insert(QStringLiteral("rtl"), detectTextRtl(tableText));
        blocksOrder(i, j);
        return block;
    }

    void blocksOrder(int &i, int j) const { i = j; }

    // -----------------------------------------------------------------------
    // Code highlighting for preview
    // -----------------------------------------------------------------------

    struct LangConfig {
        QString lineComment;
        QString blockStart;
        QString blockEnd;
        bool markup = false;
        bool plain = false;
        bool propertyKeys = false;
        bool dashCommentsOnly = false;
    };

    static LangConfig langConfig(const QString &language)
    {
        const QString l = language.toLower();
        LangConfig c;
        if (l.isEmpty()) {
            c.lineComment = QStringLiteral("//");
            c.blockStart = QStringLiteral("/*");
            c.blockEnd = QStringLiteral("*/");
            return c;
        }
        static const QSet<QString> hashLangs = {
            QStringLiteral("python"), QStringLiteral("py"), QStringLiteral("bash"), QStringLiteral("sh"),
            QStringLiteral("shell"), QStringLiteral("zsh"), QStringLiteral("fish"), QStringLiteral("yaml"),
            QStringLiteral("yml"), QStringLiteral("toml"), QStringLiteral("ini"), QStringLiteral("ruby"),
            QStringLiteral("rb"), QStringLiteral("perl"), QStringLiteral("pl"), QStringLiteral("r"),
            QStringLiteral("dockerfile"), QStringLiteral("makefile"), QStringLiteral("make"),
            QStringLiteral("cmake"), QStringLiteral("powershell"), QStringLiteral("ps1"),
            QStringLiteral("nix")
        };
        static const QSet<QString> cssLangs = {
            QStringLiteral("css"), QStringLiteral("scss"), QStringLiteral("less")
        };
        static const QSet<QString> markupLangs = {
            QStringLiteral("html"), QStringLiteral("xml"), QStringLiteral("svg"), QStringLiteral("vue")
        };
        static const QSet<QString> plainLangs = {
            QStringLiteral("text"), QStringLiteral("txt"), QStringLiteral("plain"), QStringLiteral("markdown"),
            QStringLiteral("md"), QStringLiteral("output"), QStringLiteral("log")
        };
        if (hashLangs.contains(l)) {
            c.lineComment = QStringLiteral("#");
            c.propertyKeys = (l == QLatin1String("yaml") || l == QLatin1String("yml")
                              || l == QLatin1String("toml") || l == QLatin1String("ini"));
        } else if (l == QLatin1String("sql")) {
            c.lineComment = QStringLiteral("--");
            c.blockStart = QStringLiteral("/*");
            c.blockEnd = QStringLiteral("*/");
        } else if (l == QLatin1String("lua")) {
            c.lineComment = QStringLiteral("--");
            c.blockStart = QStringLiteral("--[[");
            c.blockEnd = QStringLiteral("]]");
        } else if (cssLangs.contains(l)) {
            c.lineComment = (l == QLatin1String("css")) ? QString() : QStringLiteral("//");
            c.blockStart = QStringLiteral("/*");
            c.blockEnd = QStringLiteral("*/");
            c.propertyKeys = true;
        } else if (markupLangs.contains(l)) {
            c.markup = true;
            c.blockStart = QStringLiteral("<!--");
            c.blockEnd = QStringLiteral("-->");
        } else if (l == QLatin1String("json")) {
            c.propertyKeys = true;
        } else if (plainLangs.contains(l)) {
            c.plain = true;
        } else {
            c.lineComment = QStringLiteral("//");
            c.blockStart = QStringLiteral("/*");
            c.blockEnd = QStringLiteral("*/");
            c.propertyKeys = (l == QLatin1String("json") || l == QLatin1String("qml")
                              || l == QLatin1String("jsonc") || l == QLatin1String("json5"));
        }
        return c;
    }

    static const QSet<QString> &keywordSet()
    {
        static const QSet<QString> keywords = {
            QStringLiteral("if"), QStringLiteral("else"), QStringLiteral("elif"), QStringLiteral("for"),
            QStringLiteral("while"), QStringLiteral("do"), QStringLiteral("return"), QStringLiteral("break"),
            QStringLiteral("continue"), QStringLiteral("switch"), QStringLiteral("case"),
            QStringLiteral("default"), QStringLiteral("function"), QStringLiteral("fn"), QStringLiteral("func"),
            QStringLiteral("def"), QStringLiteral("lambda"), QStringLiteral("class"), QStringLiteral("struct"),
            QStringLiteral("enum"), QStringLiteral("union"), QStringLiteral("interface"), QStringLiteral("trait"),
            QStringLiteral("impl"), QStringLiteral("extends"), QStringLiteral("implements"),
            QStringLiteral("import"), QStringLiteral("from"), QStringLiteral("export"), QStringLiteral("as"),
            QStringLiteral("in"), QStringLiteral("is"), QStringLiteral("not"), QStringLiteral("and"),
            QStringLiteral("or"), QStringLiteral("with"), QStringLiteral("try"), QStringLiteral("except"),
            QStringLiteral("finally"), QStringLiteral("raise"), QStringLiteral("throw"), QStringLiteral("catch"),
            QStringLiteral("new"), QStringLiteral("delete"), QStringLiteral("this"), QStringLiteral("self"),
            QStringLiteral("super"), QStringLiteral("const"), QStringLiteral("let"), QStringLiteral("var"),
            QStringLiteral("static"), QStringLiteral("public"), QStringLiteral("private"),
            QStringLiteral("protected"), QStringLiteral("readonly"), QStringLiteral("async"),
            QStringLiteral("await"), QStringLiteral("yield"), QStringLiteral("async"), QStringLiteral("type"),
            QStringLiteral("typedef"), QStringLiteral("using"), QStringLiteral("namespace"),
            QStringLiteral("package"), QStringLiteral("module"), QStringLiteral("library"), QStringLiteral("use"),
            QStringLiteral("mod"), QStringLiteral("pub"), QStringLiteral("mut"), QStringLiteral("match"),
            QStringLiteral("where"), QStringLiteral("go"), QStringLiteral("defer"), QStringLiteral("chan"),
            QStringLiteral("select"), QStringLiteral("range"), QStringLiteral("map"), QStringLiteral("pass"),
            QStringLiteral("with"), QStringLiteral("assert"), QStringLiteral("del"), QStringLiteral("global"),
            QStringLiteral("nonlocal"), QStringLiteral("echo"), QStringLiteral("fi"), QStringLiteral("then"),
            QStringLiteral("done"), QStringLiteral("esac"), QStringLiteral("local"), QStringLiteral("set"),
            QStringLiteral("true"), QStringLiteral("false"), QStringLiteral("null"), QStringLiteral("nil"),
            QStringLiteral("none"), QStringLiteral("None"), QStringLiteral("True"), QStringLiteral("False"),
            QStringLiteral("undefined"), QStringLiteral("void"), QStringLiteral("auto"), QStringLiteral("extern"),
            QStringLiteral("inline"), QStringLiteral("sizeof"), QStringLiteral("template"), QStringLiteral("typename"),
            QStringLiteral("virtual"), QStringLiteral("override"), QStringLiteral("final"), QStringLiteral("friend"),
            QStringLiteral("operator"), QStringLiteral("explicit"), QStringLiteral("mutable"),
            QStringLiteral("property"), QStringLiteral("signal"), QStringLiteral("required"), QStringLiteral("on"),
            QStringLiteral("component"), QStringLiteral("pragma"), QStringLiteral("alias"), QStringLiteral("list"),
            QStringLiteral("dict"), QStringLiteral("set"), QStringLiteral("int"), QStringLiteral("float"),
            QStringLiteral("double"), QStringLiteral("bool"), QStringLiteral("boolean"), QStringLiteral("string"),
            QStringLiteral("char"), QStringLiteral("long"), QStringLiteral("short"), QStringLiteral("unsigned"),
            QStringLiteral("signed"), QStringLiteral("number"), QStringLiteral("any"), QStringLiteral("unknown"),
            QStringLiteral("never"), QStringLiteral("interface"), QStringLiteral("keyof"), QStringLiteral("extends")
        };
        return keywords;
    }

    QString highlightCodeHtml(const QString &code, const QString &language) const
    {
        if (code.isEmpty())
            return QString();
        const LangConfig cfg = langConfig(language);
        const QStringList lines = code.split(QLatin1Char('\n'));
        const QSet<QString> &keywords = keywordSet();

        auto escapedWithSpaces = [](const QString &text) {
            QString out;
            out.reserve(text.size() + 12);
            for (const QChar ch : text) {
                if (ch == QLatin1Char(' ')) {
                    out += QLatin1String("&nbsp;");
                } else if (ch == QLatin1Char('\t')) {
                    out += QLatin1String("&nbsp;&nbsp;&nbsp;&nbsp;");
                } else if (ch == QLatin1Char('&')) {
                    out += QLatin1String("&amp;");
                } else if (ch == QLatin1Char('<')) {
                    out += QLatin1String("&lt;");
                } else if (ch == QLatin1Char('>')) {
                    out += QLatin1String("&gt;");
                } else {
                    out += ch;
                }
            }
            return out;
        };
        auto colored = [&escapedWithSpaces](const QString &color, const QString &text) {
            return QStringLiteral("<span style=\"color:") + color + QStringLiteral(";\">")
                   + escapedWithSpaces(text) + QStringLiteral("</span>");
        };

        QString html;
        html.reserve(code.size() * 2 + 64);
        bool inBlockComment = false;

        for (int lineIndex = 0; lineIndex < lines.size(); ++lineIndex) {
            if (lineIndex > 0)
                html += QStringLiteral("<br/>");
            html += QStringLiteral("&#8206;"); // LRM keeps every code line left-to-right.

            const QString &line = lines.at(lineIndex);

            if (cfg.plain) {
                html += escapedWithSpaces(line);
                continue;
            }

            QString plain;
            auto flushPlain = [&]() {
                if (plain.isEmpty())
                    return;
                html += escapedWithSpaces(plain);
                plain.clear();
            };

            int pos = 0;
            const int len = line.size();
            while (pos < len) {
                if (inBlockComment) {
                    const int end = line.indexOf(cfg.blockEnd, pos);
                    if (end < 0) {
                        flushPlain();
                        html += colored(p.hlComment, line.mid(pos));
                        pos = len;
                    } else {
                        flushPlain();
                        html += colored(p.hlComment, line.mid(pos, end + cfg.blockEnd.size() - pos));
                        pos = end + cfg.blockEnd.size();
                        inBlockComment = false;
                    }
                    continue;
                }

                if (!cfg.blockStart.isEmpty() && line.mid(pos).startsWith(cfg.blockStart)) {
                    flushPlain();
                    const int end = line.indexOf(cfg.blockEnd, pos + cfg.blockStart.size());
                    if (end < 0) {
                        html += colored(p.hlComment, line.mid(pos));
                        inBlockComment = true;
                        pos = len;
                    } else {
                        html += colored(p.hlComment, line.mid(pos, end + cfg.blockEnd.size() - pos));
                        pos = end + cfg.blockEnd.size();
                    }
                    continue;
                }

                if (!cfg.lineComment.isEmpty() && line.mid(pos).startsWith(cfg.lineComment)) {
                    flushPlain();
                    html += colored(p.hlComment, line.mid(pos));
                    pos = len;
                    continue;
                }

                const QChar ch = line.at(pos);

                if (cfg.markup && ch == QLatin1Char('<')) {
                    flushPlain();
                    const int end = line.indexOf(QLatin1Char('>'), pos);
                    if (end < 0) {
                        html += colored(p.hlTag, line.mid(pos));
                        pos = len;
                    } else {
                        html += colored(p.hlTag, line.mid(pos, end - pos + 1));
                        pos = end + 1;
                    }
                    continue;
                }

                if (ch == QLatin1Char('"') || ch == QLatin1Char('\'') || ch == QLatin1Char('`')) {
                    flushPlain();
                    const QChar quote = ch;
                    int end = pos + 1;
                    while (end < len) {
                        if (line.at(end) == QLatin1Char('\\')) {
                            end += 2;
                            continue;
                        }
                        if (line.at(end) == quote) {
                            ++end;
                            break;
                        }
                        ++end;
                    }
                    if (end > len)
                        end = len;
                    html += colored(p.hlString, line.mid(pos, end - pos));
                    pos = end;
                    continue;
                }

                if (ch >= QLatin1Char('0') && ch <= QLatin1Char('9')) {
                    int end = pos + 1;
                    while (end < len) {
                        const QChar c = line.at(end);
                        if (c.isLetterOrNumber() || c == QLatin1Char('_') || c == QLatin1Char('\'')) {
                            ++end;
                        } else if (c == QLatin1Char('.') && end + 1 < len && line.at(end + 1).isDigit()) {
                            ++end;
                        } else {
                            break;
                        }
                    }
                    flushPlain();
                    html += colored(p.hlNumber, line.mid(pos, end - pos));
                    pos = end;
                    continue;
                }

                if (ch.isLetter() || ch == QLatin1Char('_') || ch == QLatin1Char('$')) {
                    int end = pos + 1;
                    while (end < len) {
                        const QChar c = line.at(end);
                        if (c.isLetterOrNumber() || c == QLatin1Char('_') || c == QLatin1Char('$'))
                            ++end;
                        else
                            break;
                    }
                    const QString word = line.mid(pos, end - pos);
                    int next = end;
                    while (next < len && line.at(next) == QLatin1Char(' '))
                        ++next;
                    flushPlain();
                    if (keywords.contains(word)) {
                        html += colored(p.hlKeyword, word);
                    } else if (next < len && line.at(next) == QLatin1Char('(')) {
                        html += colored(p.hlFunction, word);
                    } else if (cfg.propertyKeys && next < len && line.at(next) == QLatin1Char(':')) {
                        html += colored(p.hlProperty, word);
                    } else {
                        plain += word;
                    }
                    pos = end;
                    continue;
                }

                plain += ch;
                ++pos;
            }
            flushPlain();
        }
        return html;
    }

public:
    // Used by MarkdownParser::highlightCode.
    QString highlight(const QString &code, const QString &language) const
    {
        return highlightCodeHtml(code, language);
    }
};

} // namespace

// ---------------------------------------------------------------------------
// MarkdownParser
// ---------------------------------------------------------------------------

MarkdownParser::MarkdownParser(QObject *parent)
    : QObject(parent)
{
}

QVariantList MarkdownParser::parse(const QString &markdown, const QVariantMap &palette,
                                   const QVariantMap &options) const
{
    const Palette p = paletteFromMap(palette);
    QUrl baseUrl;
    bool hasBase = false;
    if (options.contains(QStringLiteral("baseUrl"))) {
        const QVariant v = options.value(QStringLiteral("baseUrl"));
        baseUrl = (v.typeId() == QMetaType::QUrl) ? v.toUrl() : QUrl(v.toString());
        hasBase = baseUrl.isValid() && !baseUrl.isEmpty();
    }
    BlockParser parser(p, baseUrl, hasBase);
    return parser.parse(markdown);
}

QString MarkdownParser::highlightCode(const QString &code, const QString &language,
                                      const QVariantMap &palette) const
{
    const Palette p = paletteFromMap(palette);
    BlockParser parser(p, QUrl(), false);
    return parser.highlight(code, language);
}
