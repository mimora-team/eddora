#pragma once

#include <QChar>
#include <QHash>
#include <QPair>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVector>

// Offline fallback word lists plus the operating system's native spell-check
// service. Language detection is script-aware and scores candidate languages
// against the text before checking it.
class SpellChecker
{
public:
    struct Issue {
        int start = 0;
        int length = 0;
        QString word;
    };

    struct LanguageInfo {
        QString tag;
        QString name;
    };

    SpellChecker();

    static QVector<LanguageInfo> availableLanguages();
    static QString languageName(const QString &tag);

    void setPreferredLanguage(const QString &tag);
    QString preferredLanguage() const { return m_preferred; }

    bool isCorrect(const QString &word, const QString &languageTag = QString()) const;

    QVector<Issue> findIssues(const QString &text,
                              int start = 0,
                              int end = -1,
                              const QVector<QPair<int, int>> &skipRanges = {}) const;

    QStringList suggestions(const QString &word,
                            int limit = 5,
                            const QString &languageTag = QString()) const;

    QString languageForWord(const QString &word) const;

    void ignoreWord(const QString &word);
    static void addPersonalWord(const QString &word);

    static bool isLatinLetter(QChar ch);
    static bool isArabicLetter(QChar ch);

private:
    enum ScriptKind {
        ScriptLatin = 0,
        ScriptArabic,
        ScriptCyrillic,
        ScriptGreek,
        ScriptHebrew,
        ScriptDevanagari,
        ScriptHan,
        ScriptKana,
        ScriptHangul,
        ScriptThai,
        ScriptOther,
    };

    static QString normalizeLatin(const QString &word);
    static QString normalizeArabic(const QString &word);
    static ScriptKind scriptForChar(QChar ch);
    static ScriptKind scriptForWord(const QString &word);
    static ScriptKind scriptForLanguageTag(const QString &tag);

    bool isCorrectLatin(const QString &normalized) const;
    bool isCorrectArabic(const QString &normalized) const;
    bool isCorrectInLanguage(const QString &word, const QString &tag) const;
    bool isAlwaysAllowed(const QString &word) const;
    bool isIgnoredOrPersonal(const QString &word) const;
    QStringList candidatesForScript(ScriptKind script) const;
    QString defaultLanguageForScript(ScriptKind script,
                                     const QStringList &candidates) const;
    QString resolveLanguage(const QString &word, const QString &explicitTag) const;
    bool isBuiltinEnglishTag(const QString &tag) const;
    bool isBuiltinArabicTag(const QString &tag) const;

    QString m_preferred = QStringLiteral("auto");
    mutable QHash<int, QString> m_detectedByScript;
    mutable QSet<QString> m_ignored;
};
