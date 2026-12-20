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

} // namespace MarkdownEditing
