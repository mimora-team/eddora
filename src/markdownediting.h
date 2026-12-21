#pragma once

#include <QString>
#include <QVector>

namespace MarkdownEditing {

struct ListEnterResult
{
    bool handled = false;
    bool clearLine = false;
    QString insertText;
    int cursorOffset = 0;
};

struct FindOptions
{
    bool caseSensitive = false;
    bool wholeWord = false;
    bool regex = false;
};

struct FindMatch
{
    int start = 0;
    int length = 0;
    QString replacement;
};

struct FindResult
{
    QVector<FindMatch> matches;
    QString error;
};

// Computes what pressing Enter should do inside a Markdown list line.
// Non-empty bullet, numbered and task items continue with the same marker at
// the same indentation (task items start unchecked, numbered items increment);
// pressing Enter on an empty list item clears the marker into a normal line.
ListEnterResult listEnterAction(const QString &line, int cursorColumn);

// Toggles the task checkbox on a single Markdown source line. Returns the
// original line unchanged when it is not a task item.
QString toggleTaskInLine(const QString &line);

// Finds literal or regular-expression matches in a document. Literal searches
// ignore case unless caseSensitive is set; wholeWord limits matches to word
// boundaries. For regular expressions, replacement supports $1..$99, ${name},
// $&, $0, $$ and \n / \t / \\ escapes. Invalid patterns return an error message
// and no matches.
FindResult findMatches(const QString &text,
                       const QString &query,
                       const QString &replacement,
                       const FindOptions &options);

} // namespace MarkdownEditing
