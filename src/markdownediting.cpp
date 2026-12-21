#include "markdownediting.h"

#include <QRegularExpression>

namespace MarkdownEditing {

ListEnterResult listEnterAction(const QString &line, int cursorColumn)
{
    ListEnterResult result;
    if (cursorColumn < 0 || cursorColumn > line.size())
        return result;

    enum class Kind { None, Task, Numbered, Bullet };
    Kind kind = Kind::None;
    QRegularExpressionMatch match;

    static const QRegularExpression taskRe(
        QStringLiteral("^([ \\t]*)([-*+])([ \\t]+)(\\[[ xX]\\])([ \\t]+)"));
    static const QRegularExpression numberedRe(
        QStringLiteral("^([ \\t]*)(\\d{1,9})([.)])([ \\t]+)"));
    static const QRegularExpression bulletRe(
        QStringLiteral("^([ \\t]*)([-*+])([ \\t]+)"));

    match = taskRe.match(line);
    if (match.hasMatch()) {
        kind = Kind::Task;
    } else {
        match = numberedRe.match(line);
        if (match.hasMatch()) {
            kind = Kind::Numbered;
        } else {
            match = bulletRe.match(line);
            if (match.hasMatch())
                kind = Kind::Bullet;
        }
    }
    if (kind == Kind::None)
        return result;

    const int prefixLength = match.capturedLength(0);
    if (cursorColumn < prefixLength)
        return result;

    const QString rest = line.mid(prefixLength);
    if (rest.trimmed().isEmpty()) {
        result.handled = true;
        result.clearLine = true;
        return result;
    }

    QString nextPrefix;
    if (kind == Kind::Task) {
        nextPrefix = match.captured(1) + match.captured(2) + match.captured(3)
                     + QStringLiteral("[ ]") + match.captured(5);
    } else if (kind == Kind::Numbered) {
        bool ok = false;
        const int number = match.captured(2).toInt(&ok);
        const int next = ok ? number + 1 : 1;
        nextPrefix = match.captured(1) + QString::number(next) + match.captured(3)
                     + match.captured(4);
    } else {
        nextPrefix = match.captured(1) + match.captured(2) + match.captured(3);
    }

    result.handled = true;
    result.insertText = QLatin1Char('\n') + nextPrefix;
    result.cursorOffset = result.insertText.size();
    return result;
}

QString toggleTaskInLine(const QString &line)
{
    static const QRegularExpression taskRe(
        QStringLiteral("^([ \\t]*[-*+][ \\t]+\\[)([ xX])(\\])"));
    const QRegularExpressionMatch match = taskRe.match(line);
    if (!match.hasMatch())
        return line;
    const QString current = match.captured(2);
    const QString next = (current == QLatin1String("x") || current == QLatin1String("X"))
                             ? QStringLiteral(" ")
                             : QStringLiteral("x");
    QString updated = line;
    updated.replace(match.capturedStart(2), match.capturedLength(2), next);
    return updated;
}

namespace {

bool isWordChar(QChar ch)
{
    return ch.isLetterOrNumber() || ch.isMark() || ch == QLatin1Char('_');
}

bool hasWordBoundaries(const QString &text, int start, int length)
{
    if (length <= 0)
        return false;
    const int end = start + length;
    const QChar first = text.at(start);
    const QChar last = text.at(end - 1);
    if (isWordChar(first) && start > 0 && isWordChar(text.at(start - 1)))
        return false;
    if (isWordChar(last) && end < text.size() && isWordChar(text.at(end)))
        return false;
    return true;
}

QString captureGroup(const QRegularExpressionMatch &match, const QString &name)
{
    if (name.isEmpty())
        return QString();
    bool ok = false;
    const int number = name.toInt(&ok);
    if (ok) {
        if (number < 0 || number > match.lastCapturedIndex())
            return QString();
        return match.captured(number);
    }
    return match.captured(name);
}

QString expandRegexReplacement(const QString &replacement,
                               const QRegularExpressionMatch &match)
{
    QString out;
    out.reserve(replacement.size());
    const int n = replacement.size();
    int i = 0;
    while (i < n) {
        const QChar ch = replacement.at(i);
        if (ch == QLatin1Char('$') && i + 1 < n) {
            const QChar next = replacement.at(i + 1);
            if (next == QLatin1Char('$')) {
                out += QLatin1Char('$');
                i += 2;
                continue;
            }
            if (next == QLatin1Char('&')) {
                out += match.captured(0);
                i += 2;
                continue;
            }
            if (next == QLatin1Char('{')) {
                const int close = replacement.indexOf(QLatin1Char('}'), i + 2);
                if (close > i + 2) {
                    out += captureGroup(match, replacement.mid(i + 2, close - i - 2));
                    i = close + 1;
                    continue;
                }
            }
            if (next.isDigit()) {
                int digits = 1;
                if (i + 2 < n && replacement.at(i + 2).isDigit())
                    digits = 2;
                bool ok = false;
                const int number = replacement.mid(i + 1, digits).toInt(&ok);
                if (ok && number <= match.lastCapturedIndex()) {
                    out += match.captured(number);
                    i += 1 + digits;
                    continue;
                }
                if (digits == 2) {
                    const int single = replacement.at(i + 1).digitValue();
                    if (single <= match.lastCapturedIndex()) {
                        out += match.captured(single);
                        i += 2;
                        continue;
                    }
                }
            }
        } else if (ch == QLatin1Char('\\') && i + 1 < n) {
            const QChar next = replacement.at(i + 1);
            if (next == QLatin1Char('n')) {
                out += QLatin1Char('\n');
                i += 2;
                continue;
            }
            if (next == QLatin1Char('t')) {
                out += QLatin1Char('\t');
                i += 2;
                continue;
            }
            if (next == QLatin1Char('\\') || next == QLatin1Char('$')) {
                out += next;
                i += 2;
                continue;
            }
            if (next.isDigit()) {
                bool ok = false;
                const int number = QString(next).toInt(&ok);
                if (ok && number <= match.lastCapturedIndex()) {
                    out += match.captured(number);
                    i += 2;
                    continue;
                }
            }
        }
        out += ch;
        ++i;
    }
    return out;
}

} // namespace

FindResult findMatches(const QString &text,
                       const QString &query,
                       const QString &replacement,
                       const FindOptions &options)
{
    FindResult result;
    if (query.isEmpty())
        return result;

    if (!options.regex) {
        const Qt::CaseSensitivity sensitivity =
            options.caseSensitive ? Qt::CaseSensitive : Qt::CaseInsensitive;
        int from = 0;
        while (from <= text.size()) {
            const int start = text.indexOf(query, from, sensitivity);
            if (start < 0)
                break;
            const int length = query.size();
            if (!options.wholeWord || hasWordBoundaries(text, start, length)) {
                FindMatch match;
                match.start = start;
                match.length = length;
                match.replacement = replacement;
                result.matches.append(match);
            }
            from = start + qMax(1, length);
        }
        return result;
    }

    QRegularExpression expression(query);
    QRegularExpression::PatternOptions patternOptions =
        QRegularExpression::UseUnicodePropertiesOption;
    if (!options.caseSensitive)
        patternOptions |= QRegularExpression::CaseInsensitiveOption;
    expression.setPatternOptions(patternOptions);
    if (!expression.isValid()) {
        result.error = expression.errorString();
        return result;
    }

    QRegularExpressionMatchIterator iterator = expression.globalMatch(text);
    while (iterator.hasNext()) {
        const QRegularExpressionMatch match = iterator.next();
        const int start = match.capturedStart(0);
        const int length = match.capturedLength(0);
        if (length <= 0)
            continue;
        if (options.wholeWord && !hasWordBoundaries(text, start, length))
            continue;
        FindMatch entry;
        entry.start = start;
        entry.length = length;
        entry.replacement = expandRegexReplacement(replacement, match);
        result.matches.append(entry);
    }
    return result;
}

} // namespace MarkdownEditing
