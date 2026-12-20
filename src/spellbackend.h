#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

struct SpellLanguageInfo {
    QString tag;
    QString name;
};

// Thin wrapper around the operating system's native spell-checking service.
// It returns false/empty when no native service or dictionary is available so
// SpellChecker can fall back to its bundled word lists.
namespace SpellNative {

bool available();
QVector<SpellLanguageInfo> languages();
bool check(const QString &word, const QString &tag);
QStringList suggest(const QString &word, const QString &tag, int limit);

} // namespace SpellNative
