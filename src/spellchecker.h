#pragma once

#include <QChar>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>

// Offline word-list spell checker for the editor. English and Arabic
// dictionaries are compiled into resources so spell checking never touches
// the network or relies on system dictionaries.
class SpellChecker
{
public:
    struct Issue {
        int start = 0;
        int length = 0;
        QString word;
    };

    SpellChecker();

    // Checks a single word (with punctuation already trimmed).
    bool isCorrect(const QString &word) const;

    // Finds misspelled words in [start, end), skipping protected ranges.
    QVector<Issue> findIssues(const QString &text,
                              int start = 0,
                              int end = -1,
                              const QVector<QPair<int, int>> &skipRanges = {}) const;

    // Returns close dictionary matches (useful for future suggestion UI and
    // tests).
    QStringList suggestions(const QString &word, int limit = 5) const;

    static bool isLatinLetter(QChar ch);
    static bool isArabicLetter(QChar ch);

private:
    static QString normalizeLatin(const QString &word);
    static QString normalizeArabic(const QString &word);
    bool isCorrectLatin(const QString &normalized) const;
    bool isCorrectArabic(const QString &normalized) const;
};
