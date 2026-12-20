#pragma once

#include <QString>

namespace MarkdownEditing {

struct ListEnterResult
{
    bool handled = false;
    bool clearLine = false;
    QString insertText;
    int cursorOffset = 0;
};

// Computes what pressing Enter should do inside a Markdown list line.
// Non-empty bullet, numbered and task items continue with the same marker at
// the same indentation (task items start unchecked, numbered items increment);
// pressing Enter on an empty list item clears the marker into a normal line.
ListEnterResult listEnterAction(const QString &line, int cursorColumn);

// Toggles the task checkbox on a single Markdown source line. Returns the
// original line unchanged when it is not a task item.
QString toggleTaskInLine(const QString &line);

} // namespace MarkdownEditing
