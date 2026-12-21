#include "spellchecker.h"

#include "spellbackend.h"

#include <QFile>
#include <QLocale>
#include <QMap>
#include <QSettings>

#include <algorithm>
#include <functional>
#include <memory>

namespace {

struct Dictionaries {
    QStringList english;
    QStringList arabic;
    QSet<QString> allowedLatin;
    QSet<QString> allowedArabic;
};

struct LanguagePool {
    QVector<SpellChecker::LanguageInfo> languages;
    QSet<QString> nativeTags;
    QSet<QString> builtinTags;
};

bool binaryContains(const QStringList &list, const QString &word)
{
    return !word.isEmpty()
           && std::binary_search(list.cbegin(), list.cend(), word);
}

QStringList loadWords(const QString &path, QString (*normalize)(const QString &))
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QByteArray data = file.readAll();
    if (data.startsWith("\xEF\xBB\xBF"))
        data.remove(0, 3);
    const QList<QByteArray> lines = data.split('\n');
    QStringList words;
    words.reserve(lines.size());
    for (const QByteArray &rawLine : lines) {
        const QString line = QString::fromUtf8(rawLine).trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
            continue;
        const QString normalized = normalize(line);
        if (!normalized.isEmpty())
            words.append(normalized);
    }
    std::sort(words.begin(), words.end());
    words.erase(std::unique(words.begin(), words.end()), words.end());
    return words;
}

QString normalizeArabicForStorage(const QString &word)
{
    QString out;
    out.reserve(word.size());
    for (const QChar ch : word) {
        const ushort u = ch.unicode();
        if (u == 0x0640)
            continue;
        if ((u >= 0x064B && u <= 0x065F) || u == 0x0670 || (u >= 0x06D6 && u <= 0x06ED))
            continue;
        QChar mapped = ch;
        if (u == 0x0622 || u == 0x0623 || u == 0x0625 || u == 0x0671 || u == 0x0672
            || u == 0x0673) {
            mapped = QChar(0x0627);
        } else if (u == 0x0649 || u == 0x0626) {
            mapped = QChar(0x064A);
        } else if (u == 0x0629) {
            mapped = QChar(0x0647);
        } else if (u == 0x0624) {
            mapped = QChar(0x0648);
        }
        out.append(mapped);
    }
    return out;
}

QString normalizeLatinForStorage(const QString &word)
{
    QString normalized = word.toLower();
    for (QChar &ch : normalized) {
        if (ch == QChar(0x2019))
            ch = QLatin1Char('\'');
    }
    return normalized;
}

const Dictionaries &dictionaries()
{
    static const Dictionaries data = []() {
        Dictionaries result;
        result.english = loadWords(QStringLiteral(":/dictionaries/en.txt"),
                                   [](const QString &word) { return word.toLower(); });
        result.arabic = loadWords(QStringLiteral(":/dictionaries/ar.txt"),
                                  [](const QString &word) {
                                      return normalizeArabicForStorage(word);
                                  });

        // Product names, technical terms and Markdown vocabulary that
        // writers expect not to be flagged in this editor.
        const QStringList allowed = {
            QStringLiteral("eddora"), QStringLiteral("mimora"), QStringLiteral("vazirmatn"),
            QStringLiteral("jetbrains"), QStringLiteral("mermaid"), QStringLiteral("markdown"),
            QStringLiteral("github"), QStringLiteral("lucide"), QStringLiteral("checkbox"),
            QStringLiteral("checkboxes"), QStringLiteral("scrollbar"), QStringLiteral("tooltip"),
            QStringLiteral("tooltips"), QStringLiteral("dropdown"), QStringLiteral("shortcode"),
            QStringLiteral("html"), QStringLiteral("htmls"), QStringLiteral("pdf"),
            QStringLiteral("pdfs"), QStringLiteral("svg"), QStringLiteral("svgs"),
            QStringLiteral("json"), QStringLiteral("yaml"), QStringLiteral("toml"),
            QStringLiteral("qml"), QStringLiteral("url"), QStringLiteral("urls"),
            QStringLiteral("api"), QStringLiteral("apis"), QStringLiteral("gfm"),
            QStringLiteral("rtl"), QStringLiteral("ltr"), QStringLiteral("regex"),
            QStringLiteral("runtime"), QStringLiteral("plugin"), QStringLiteral("plugins"),
            QStringLiteral("repo"), QStringLiteral("repos"), QStringLiteral("config"),
            QStringLiteral("frontmatter"), QStringLiteral("codebase"),
            QStringLiteral("draggable"), QStringLiteral("monospaced"),
            QStringLiteral("scrollable"), QStringLiteral("clickable"),
            QStringLiteral("resizable"), QStringLiteral("editable"),
            QStringLiteral("toolbar"), QStringLiteral("menubar"), QStringLiteral("titlebar"),
            QStringLiteral("filename"), QStringLiteral("filepath"), QStringLiteral("filesystem"),
            QStringLiteral("renderer"), QStringLiteral("offline"), QStringLiteral("online"),
            QStringLiteral("changelog"), QStringLiteral("readme"), QStringLiteral("roadmap"),
            QStringLiteral("website"), QStringLiteral("webpage"), QStringLiteral("workflow"),
            QStringLiteral("worktree"), QStringLiteral("screenshots"), QStringLiteral("screenshot"),
            QStringLiteral("autosave"), QStringLiteral("autosaved"), QStringLiteral("shortcuts"),
        };
        for (const QString &word : allowed)
            result.allowedLatin.insert(normalizeLatinForStorage(word));
        result.english.append(allowed);
        std::sort(result.english.begin(), result.english.end());
        result.english.erase(std::unique(result.english.begin(), result.english.end()),
                             result.english.end());

        const QStringList allowedArabic = {
            QStringLiteral("ادورا"), QStringLiteral("ماركداون"), QStringLiteral("اكواد"),
        };
        for (const QString &word : allowedArabic)
            result.allowedArabic.insert(normalizeArabicForStorage(word));
        result.arabic.append(allowedArabic);
        std::sort(result.arabic.begin(), result.arabic.end());
        result.arabic.erase(std::unique(result.arabic.begin(), result.arabic.end()),
                            result.arabic.end());
        return result;
    }();
    return data;
}

const LanguagePool &languagePool()
{
    static const LanguagePool pool = []() {
        LanguagePool result;
        const QString forceBuiltin = qEnvironmentVariable("EDDORA_FORCE_BUILTIN_SPELL").trimmed().toLower();
        const bool skipNative = forceBuiltin == QLatin1String("1")
                                || forceBuiltin == QLatin1String("true");
        const QVector<SpellLanguageInfo> native =
            skipNative ? QVector<SpellLanguageInfo>() : SpellNative::languages();
        for (const SpellLanguageInfo &language : native) {
            const QString lower = language.tag.toLower();
            if (lower.isEmpty() || result.nativeTags.contains(lower))
                continue;
            result.nativeTags.insert(lower);
            result.languages.append({ language.tag, language.name });
        }
        auto hasBase = [&result](const QString &base) {
            for (const QString &tag : result.nativeTags) {
                if (tag == base || tag.startsWith(base + QLatin1Char('-'))
                    || tag.startsWith(base + QLatin1Char('_'))) {
                    return true;
                }
            }
            return false;
        };
        if (!hasBase(QStringLiteral("en"))) {
            result.languages.append({ QStringLiteral("en"), QStringLiteral("English (built-in)") });
            result.builtinTags.insert(QStringLiteral("en"));
        }
        if (!hasBase(QStringLiteral("ar"))) {
            result.languages.append({ QStringLiteral("ar"), QStringLiteral("Arabic (built-in)") });
            result.builtinTags.insert(QStringLiteral("ar"));
        }
        std::sort(result.languages.begin(), result.languages.end(),
                  [](const SpellChecker::LanguageInfo &left,
                     const SpellChecker::LanguageInfo &right) {
                      const int byName = left.name.localeAwareCompare(right.name);
                      if (byName != 0)
                          return byName < 0;
                      return left.tag.localeAwareCompare(right.tag) < 0;
                  });
        return result;
    }();
    return pool;
}

std::unique_ptr<QSettings> makeSettings()
{
    const QString testSettings = qEnvironmentVariable("EDDORA_TEST_SETTINGS");
    if (!testSettings.isEmpty())
        return std::make_unique<QSettings>(testSettings, QSettings::IniFormat);
    return std::make_unique<QSettings>(QStringLiteral("Eddora"), QStringLiteral("Eddora"));
}

QString storedWordFor(const QString &word)
{
    for (const QChar ch : word) {
        if (SpellChecker::isArabicLetter(ch))
            return normalizeArabicForStorage(word);
        if (ch.isLetter())
            return normalizeLatinForStorage(word);
    }
    return word.toLower();
}

QSet<QString> &personalWordsCache()
{
    static QSet<QString> words = []() {
        QSet<QString> loaded;
        const QStringList saved = makeSettings()->value(QStringLiteral("spellPersonalWords")).toStringList();
        for (const QString &word : saved) {
            const QString normalized = storedWordFor(word.trimmed());
            if (!normalized.isEmpty())
                loaded.insert(normalized);
        }
        return loaded;
    }();
    return words;
}

bool isApostrophe(QChar ch)
{
    return ch == QLatin1Char('\'') || ch == QChar(0x2019);
}

bool isAsciiLetter(QChar ch)
{
    const ushort u = ch.unicode();
    return (u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z');
}

bool isMark(QChar ch)
{
    return ch.category() == QChar::Mark_NonSpacing
           || ch.category() == QChar::Mark_SpacingCombining
           || ch.category() == QChar::Mark_Enclosing;
}

bool isLatinScriptLetter(QChar ch)
{
    const ushort u = ch.unicode();
    if (isAsciiLetter(ch))
        return true;
    return (u >= 0x00C0 && u <= 0x024F) || (u >= 0x1E00 && u <= 0x1EFF);
}

bool isArabicScriptLetter(QChar ch)
{
    const ushort u = ch.unicode();
    return (u >= 0x0620 && u <= 0x064A) || (u >= 0x066E && u <= 0x06D3)
           || (u >= 0x06FA && u <= 0x06FF) || (u >= 0x0750 && u <= 0x077F)
           || (u >= 0x08A0 && u <= 0x08FF) || (u >= 0xFB50 && u <= 0xFDFF)
           || (u >= 0xFE70 && u <= 0xFEFF);
}

bool isRunChar(QChar ch)
{
    return ch.isLetter() || isMark(ch) || ch.isDigit() || ch == QLatin1Char('_')
           || isApostrophe(ch);
}

int editDistanceBounded(const QString &left, const QString &right, int limit)
{
    const int n = left.size();
    const int m = right.size();
    if (qAbs(n - m) > limit)
        return limit + 1;
    QVector<int> previous(m + 1);
    QVector<int> current(m + 1);
    for (int j = 0; j <= m; ++j)
        previous[j] = j;
    for (int i = 1; i <= n; ++i) {
        current[0] = i;
        int rowMin = current[0];
        for (int j = 1; j <= m; ++j) {
            const int cost = left.at(i - 1) == right.at(j - 1) ? 0 : 1;
            current[j] = qMin(qMin(previous[j] + 1, current[j - 1] + 1),
                              previous[j - 1] + cost);
            rowMin = qMin(rowMin, current[j]);
        }
        if (rowMin > limit)
            return limit + 1;
        previous.swap(current);
    }
    return previous[m];
}

} // namespace

SpellChecker::SpellChecker()
{
    dictionaries();
    languagePool();
    personalWordsCache();
}

QVector<SpellChecker::LanguageInfo> SpellChecker::availableLanguages()
{
    return languagePool().languages;
}

QString SpellChecker::languageName(const QString &tag)
{
    if (tag.isEmpty() || tag.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0)
        return QStringLiteral("Detect automatically");
    for (const LanguageInfo &language : languagePool().languages) {
        if (language.tag.compare(tag, Qt::CaseInsensitive) == 0)
            return language.name;
    }
    return tag;
}

void SpellChecker::setPreferredLanguage(const QString &tag)
{
    const QString normalized = tag.trimmed().isEmpty() ? QStringLiteral("auto") : tag.trimmed();
    if (m_preferred.compare(normalized, Qt::CaseInsensitive) == 0)
        return;
    m_preferred = normalized;
    m_detectedByScript.clear();
}

bool SpellChecker::isLatinLetter(QChar ch)
{
    return isLatinScriptLetter(ch);
}

bool SpellChecker::isArabicLetter(QChar ch)
{
    return isArabicScriptLetter(ch);
}

QString SpellChecker::normalizeLatin(const QString &word)
{
    return normalizeLatinForStorage(word);
}

QString SpellChecker::normalizeArabic(const QString &word)
{
    return normalizeArabicForStorage(word);
}

SpellChecker::ScriptKind SpellChecker::scriptForChar(QChar ch)
{
    if (isLatinScriptLetter(ch))
        return ScriptLatin;
    if (isArabicScriptLetter(ch))
        return ScriptArabic;
    const ushort u = ch.unicode();
    if ((u >= 0x0400 && u <= 0x052F) || (u >= 0x2DE0 && u <= 0x2DFF)
        || (u >= 0xA640 && u <= 0xA69F) || (u >= 0x1C80 && u <= 0x1C8F)) {
        return ScriptCyrillic;
    }
    if ((u >= 0x0370 && u <= 0x03FF) || (u >= 0x1F00 && u <= 0x1FFF))
        return ScriptGreek;
    if (u >= 0x0590 && u <= 0x05FF)
        return ScriptHebrew;
    if ((u >= 0x0900 && u <= 0x097F) || (u >= 0xA8E0 && u <= 0xA8FF))
        return ScriptDevanagari;
    if ((u >= 0x3400 && u <= 0x4DBF) || (u >= 0x4E00 && u <= 0x9FFF)
        || (u >= 0xF900 && u <= 0xFAFF)) {
        return ScriptHan;
    }
    if (u >= 0x3040 && u <= 0x30FF)
        return ScriptKana;
    if ((u >= 0x1100 && u <= 0x11FF) || (u >= 0xAC00 && u <= 0xD7AF))
        return ScriptHangul;
    if (u >= 0x0E00 && u <= 0x0E7F)
        return ScriptThai;
    if (ch.isLetter())
        return ScriptOther;
    return ScriptOther;
}

SpellChecker::ScriptKind SpellChecker::scriptForWord(const QString &word)
{
    int counts[ScriptOther + 1] = {};
    int seen = 0;
    for (const QChar ch : word) {
        if (isApostrophe(ch) || isMark(ch) || ch.isDigit() || ch == QLatin1Char('_'))
            continue;
        const ScriptKind script = scriptForChar(ch);
        if (script == ScriptOther)
            return ScriptOther;
        ++counts[script];
        ++seen;
    }
    if (seen == 0)
        return ScriptOther;
    ScriptKind best = ScriptOther;
    int bestCount = 0;
    for (int i = 0; i <= ScriptOther; ++i) {
        if (counts[i] > bestCount) {
            bestCount = counts[i];
            best = static_cast<ScriptKind>(i);
        }
    }
    return best;
}

SpellChecker::ScriptKind SpellChecker::scriptForLanguageTag(const QString &tag)
{
    const QLocale locale(tag);
    switch (locale.script()) {
    case QLocale::LatinScript:
        return ScriptLatin;
    case QLocale::ArabicScript:
        return ScriptArabic;
    case QLocale::CyrillicScript:
        return ScriptCyrillic;
    case QLocale::GreekScript:
        return ScriptGreek;
    case QLocale::HebrewScript:
        return ScriptHebrew;
    case QLocale::DevanagariScript:
        return ScriptDevanagari;
    case QLocale::HanScript:
    case QLocale::SimplifiedHanScript:
    case QLocale::TraditionalHanScript:
        return ScriptHan;
    case QLocale::HiraganaScript:
    case QLocale::KatakanaScript:
        return ScriptKana;
    case QLocale::HangulScript:
        return ScriptHangul;
    case QLocale::ThaiScript:
        return ScriptThai;
    default:
        break;
    }
    const QString lower = tag.toLower();
    const QString base = lower.section(QLatin1Char('-'), 0, 0).section(QLatin1Char('_'), 0, 0);
    static const QSet<QString> arabic = {
        QStringLiteral("ar"), QStringLiteral("fa"), QStringLiteral("ur"), QStringLiteral("ps"),
        QStringLiteral("ckb"), QStringLiteral("ku"), QStringLiteral("sd"), QStringLiteral("ug"),
    };
    static const QSet<QString> cyrillic = {
        QStringLiteral("ru"), QStringLiteral("uk"), QStringLiteral("be"), QStringLiteral("bg"),
        QStringLiteral("sr"), QStringLiteral("mk"), QStringLiteral("kk"), QStringLiteral("ky"),
        QStringLiteral("mn"), QStringLiteral("tg"), QStringLiteral("tt"), QStringLiteral("ba"),
    };
    static const QSet<QString> greek = { QStringLiteral("el") };
    static const QSet<QString> hebrew = { QStringLiteral("he"), QStringLiteral("iw"), QStringLiteral("yi") };
    static const QSet<QString> devanagari = {
        QStringLiteral("hi"), QStringLiteral("mr"), QStringLiteral("ne"), QStringLiteral("sa"),
    };
    static const QSet<QString> han = { QStringLiteral("zh"), QStringLiteral("yue") };
    static const QSet<QString> kana = { QStringLiteral("ja") };
    static const QSet<QString> hangul = { QStringLiteral("ko") };
    static const QSet<QString> thai = { QStringLiteral("th") };
    if (arabic.contains(base))
        return ScriptArabic;
    if (cyrillic.contains(base))
        return ScriptCyrillic;
    if (greek.contains(base))
        return ScriptGreek;
    if (hebrew.contains(base))
        return ScriptHebrew;
    if (devanagari.contains(base))
        return ScriptDevanagari;
    if (han.contains(base))
        return ScriptHan;
    if (kana.contains(base))
        return ScriptKana;
    if (hangul.contains(base))
        return ScriptHangul;
    if (thai.contains(base))
        return ScriptThai;
    return ScriptLatin;
}

bool SpellChecker::isBuiltinEnglishTag(const QString &tag) const
{
    return languagePool().builtinTags.contains(tag.toLower())
           && tag.toLower().startsWith(QLatin1String("en"));
}

bool SpellChecker::isBuiltinArabicTag(const QString &tag) const
{
    return languagePool().builtinTags.contains(tag.toLower())
           && tag.toLower().startsWith(QLatin1String("ar"));
}

bool SpellChecker::isAlwaysAllowed(const QString &word) const
{
    const ScriptKind script = scriptForWord(word);
    if (script == ScriptArabic)
        return dictionaries().allowedArabic.contains(normalizeArabic(word));
    if (script == ScriptLatin) {
        const QString lower = normalizeLatin(word);
        if (dictionaries().allowedLatin.contains(lower))
            return true;
    }
    // Mixed script tokens are skipped earlier, but still allow Arabic/Latin
    // brand tokens regardless of which script won.
    return dictionaries().allowedLatin.contains(normalizeLatin(word))
           || dictionaries().allowedArabic.contains(normalizeArabic(word));
}

bool SpellChecker::isIgnoredOrPersonal(const QString &word) const
{
    const QString normalized = storedWordFor(word);
    if (normalized.isEmpty())
        return false;
    return m_ignored.contains(normalized) || personalWordsCache().contains(normalized);
}

bool SpellChecker::isCorrectLatin(const QString &normalized) const
{
    const QStringList &english = dictionaries().english;
    if (binaryContains(english, normalized))
        return true;
    if (!normalized.contains(QLatin1Char('\'')))
        return false;

    auto simpleCorrect = [&english](const QString &word) {
        return binaryContains(english, word);
    };
    if (normalized.endsWith(QLatin1String("'s"))
        && simpleCorrect(normalized.left(normalized.size() - 2))) {
        return true;
    }
    if (normalized.endsWith(QLatin1Char('\''))
        && simpleCorrect(normalized.left(normalized.size() - 1))) {
        return true;
    }
    if (normalized.endsWith(QLatin1String("n't"))) {
        QString base = normalized.left(normalized.size() - 3);
        if (base == QLatin1String("ca"))
            base = QStringLiteral("can");
        else if (base == QLatin1String("wo"))
            base = QStringLiteral("will");
        else if (base == QLatin1String("sha"))
            base = QStringLiteral("shall");
        if (simpleCorrect(base) || base == QLatin1String("i") || base == QLatin1String("a"))
            return true;
    }
    static const QStringList suffixes = {
        QStringLiteral("'re"), QStringLiteral("'ve"), QStringLiteral("'ll"),
        QStringLiteral("'d"), QStringLiteral("'m"),
    };
    for (const QString &suffix : suffixes) {
        if (!normalized.endsWith(suffix))
            continue;
        const QString base = normalized.left(normalized.size() - suffix.size());
        if (simpleCorrect(base) || base == QLatin1String("i") || base == QLatin1String("a"))
            return true;
    }
    static const QStringList irregular = {
        QStringLiteral("o'clock"), QStringLiteral("ma'am"), QStringLiteral("rock'n'roll"),
    };
    return irregular.contains(normalized);
}

bool SpellChecker::isCorrectArabic(const QString &normalized) const
{
    const QStringList &arabic = dictionaries().arabic;
    auto known = [&arabic](const QString &candidate) {
        return candidate.size() >= 2 && binaryContains(arabic, candidate);
    };
    if (binaryContains(arabic, normalized))
        return true;

    static const QStringList prefixes = {
        QStringLiteral("وبال"), QStringLiteral("وكال"), QStringLiteral("فبال"),
        QStringLiteral("فكال"), QStringLiteral("ولل"), QStringLiteral("بال"),
        QStringLiteral("كال"), QStringLiteral("فال"), QStringLiteral("وال"),
        QStringLiteral("ال"), QStringLiteral("لل"), QStringLiteral("ول"),
        QStringLiteral("فل"), QStringLiteral("بل"), QStringLiteral("كل"),
        QStringLiteral("و"), QStringLiteral("ف"), QStringLiteral("ب"),
        QStringLiteral("ك"), QStringLiteral("ل"),
    };
    static const QStringList suffixes = {
        QStringLiteral("هما"), QStringLiteral("كما"), QStringLiteral("ها"),
        QStringLiteral("هم"), QStringLiteral("هن"), QStringLiteral("كم"),
        QStringLiteral("كن"), QStringLiteral("نا"), QStringLiteral("ون"),
        QStringLiteral("ين"), QStringLiteral("ات"), QStringLiteral("ان"),
        QStringLiteral("وا"), QStringLiteral("يا"), QStringLiteral("تم"),
        QStringLiteral("تن"), QStringLiteral("ه"), QStringLiteral("ك"),
        QStringLiteral("ي"), QStringLiteral("ا"),
    };
    auto matchesWithSuffix = [&](const QString &word) {
        if (known(word))
            return true;
        for (const QString &suffix : suffixes) {
            if (word.size() > suffix.size() + 1 && word.endsWith(suffix)
                && known(word.left(word.size() - suffix.size()))) {
                return true;
            }
        }
        return false;
    };
    std::function<bool(const QString &, int)> matchesWithPrefix;
    matchesWithPrefix = [&](const QString &word, int depth) -> bool {
        if (matchesWithSuffix(word))
            return true;
        if (depth >= 2)
            return false;
        for (const QString &prefix : prefixes) {
            if (word.size() <= prefix.size() + 1 || !word.startsWith(prefix))
                continue;
            if (matchesWithPrefix(word.mid(prefix.size()), depth + 1))
                return true;
        }
        return false;
    };
    return matchesWithPrefix(normalized, 0);
}

bool SpellChecker::isCorrectInLanguage(const QString &word, const QString &tag) const
{
    if (word.isEmpty())
        return true;
    if (isAlwaysAllowed(word) || isIgnoredOrPersonal(word))
        return true;
    if (tag.isEmpty() || tag.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0)
        return isCorrect(word, QStringLiteral("auto"));
    if (isBuiltinEnglishTag(tag))
        return isCorrectLatin(normalizeLatin(word));
    if (isBuiltinArabicTag(tag))
        return isCorrectArabic(normalizeArabic(word));
    if (languagePool().nativeTags.contains(tag.toLower()))
        return SpellNative::check(word, tag);
    return true;
}

QStringList SpellChecker::candidatesForScript(ScriptKind script) const
{
    QStringList result;
    for (const LanguageInfo &language : languagePool().languages) {
        if (scriptForLanguageTag(language.tag) == script)
            result.append(language.tag);
    }
    return result;
}

QString SpellChecker::defaultLanguageForScript(ScriptKind script,
                                                const QStringList &candidates) const
{
    if (candidates.isEmpty())
        return QString();
    if (m_preferred.compare(QLatin1String("auto"), Qt::CaseInsensitive) != 0) {
        for (const QString &candidate : candidates) {
            if (candidate.compare(m_preferred, Qt::CaseInsensitive) == 0)
                return candidate;
        }
    }
    const QString systemTag = QLocale::system().name().replace(QLatin1Char('_'), QLatin1Char('-'));
    for (const QString &candidate : candidates) {
        if (candidate.compare(systemTag, Qt::CaseInsensitive) == 0)
            return candidate;
    }
    const QString systemBase = systemTag.section(QLatin1Char('-'), 0, 0);
    for (const QString &candidate : candidates) {
        if (candidate.section(QLatin1Char('-'), 0, 0).compare(systemBase, Qt::CaseInsensitive) == 0)
            return candidate;
    }
    static const QHash<int, QString> preferredBase = {
        { ScriptLatin, QStringLiteral("en") },
        { ScriptArabic, QStringLiteral("ar") },
        { ScriptCyrillic, QStringLiteral("ru") },
        { ScriptGreek, QStringLiteral("el") },
        { ScriptHebrew, QStringLiteral("he") },
        { ScriptDevanagari, QStringLiteral("hi") },
        { ScriptHan, QStringLiteral("zh") },
        { ScriptKana, QStringLiteral("ja") },
        { ScriptHangul, QStringLiteral("ko") },
        { ScriptThai, QStringLiteral("th") },
    };
    const QString base = preferredBase.value(script);
    if (!base.isEmpty()) {
        for (const QString &candidate : candidates) {
            if (candidate.section(QLatin1Char('-'), 0, 0).compare(base, Qt::CaseInsensitive) == 0)
                return candidate;
        }
    }
    return candidates.first();
}

QString SpellChecker::resolveLanguage(const QString &word, const QString &explicitTag) const
{
    const ScriptKind script = scriptForWord(word);
    if (script == ScriptOther)
        return QString();
    const QStringList candidates = candidatesForScript(script);
    if (candidates.isEmpty())
        return QString();

    const QString requested = explicitTag.trimmed();
    if (!requested.isEmpty() && requested.compare(QLatin1String("auto"), Qt::CaseInsensitive) != 0) {
        for (const QString &candidate : candidates) {
            if (candidate.compare(requested, Qt::CaseInsensitive) == 0)
                return candidate;
        }
    }
    if (m_preferred.compare(QLatin1String("auto"), Qt::CaseInsensitive) != 0) {
        for (const QString &candidate : candidates) {
            if (candidate.compare(m_preferred, Qt::CaseInsensitive) == 0)
                return candidate;
        }
    }
    const auto detected = m_detectedByScript.constFind(script);
    if (detected != m_detectedByScript.constEnd()) {
        for (const QString &candidate : candidates) {
            if (candidate.compare(detected.value(), Qt::CaseInsensitive) == 0)
                return candidate;
        }
    }
    if (candidates.size() == 1)
        return candidates.first();
    for (const QString &candidate : candidates) {
        if (isCorrectInLanguage(word, candidate))
            return candidate;
    }
    return defaultLanguageForScript(script, candidates);
}

QString SpellChecker::languageForWord(const QString &word) const
{
    return resolveLanguage(word, QString());
}

bool SpellChecker::isCorrect(const QString &word, const QString &languageTag) const
{
    if (word.isEmpty())
        return true;
    if (isAlwaysAllowed(word) || isIgnoredOrPersonal(word))
        return true;
    const QString tag = resolveLanguage(word, languageTag);
    if (tag.isEmpty())
        return true;
    if (isCorrectInLanguage(word, tag))
        return true;
    if (languageTag.isEmpty() || languageTag.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0) {
        const ScriptKind script = scriptForWord(word);
        for (const QString &candidate : candidatesForScript(script)) {
            if (candidate.compare(tag, Qt::CaseInsensitive) == 0)
                continue;
            if (isCorrectInLanguage(word, candidate))
                return true;
        }
    }
    return false;
}

void SpellChecker::ignoreWord(const QString &word)
{
    const QString normalized = storedWordFor(word.trimmed());
    if (!normalized.isEmpty())
        m_ignored.insert(normalized);
}

void SpellChecker::addPersonalWord(const QString &word)
{
    const QString normalized = storedWordFor(word.trimmed());
    if (normalized.isEmpty())
        return;
    QSet<QString> &cache = personalWordsCache();
    if (cache.contains(normalized))
        return;
    cache.insert(normalized);
    auto settings = makeSettings();
    QStringList saved = settings->value(QStringLiteral("spellPersonalWords")).toStringList();
    if (!saved.contains(normalized)) {
        saved.append(normalized);
        settings->setValue(QStringLiteral("spellPersonalWords"), saved);
    }
}

QVector<SpellChecker::Issue> SpellChecker::findIssues(
    const QString &text,
    int start,
    int end,
    const QVector<QPair<int, int>> &skipRanges) const
{
    QVector<Issue> issues;
    const int length = text.size();
    if (end < 0 || end > length)
        end = length;
    start = qBound(0, start, end);
    if (start >= end)
        return issues;

    QVector<QPair<int, int>> skips;
    skips.reserve(skipRanges.size());
    for (const auto &range : skipRanges) {
        const int from = qBound(start, range.first, end);
        const int to = qBound(start, range.second, end);
        if (to > from)
            skips.append({ from, to });
    }
    std::sort(skips.begin(), skips.end());
    int skipIndex = 0;
    auto jumpSkip = [&](int &pos) {
        while (skipIndex < skips.size() && skips[skipIndex].second <= pos)
            ++skipIndex;
        if (skipIndex < skips.size() && skips[skipIndex].first <= pos
            && pos < skips[skipIndex].second) {
            pos = skips[skipIndex].second;
            ++skipIndex;
            return true;
        }
        return false;
    };

    struct Token {
        int start = 0;
        int length = 0;
        QString word;
        ScriptKind script = ScriptOther;
    };
    QVector<Token> tokens;

    int i = start;
    while (i < end) {
        if (jumpSkip(i))
            continue;

        const QChar ch = text.at(i);
        if (ch == QLatin1Char('<')) {
            if (i + 1 < end) {
                const QChar next = text.at(i + 1);
                if (next.isLetter() || next == QLatin1Char('/') || next == QLatin1Char('!')
                    || next == QLatin1Char('?')) {
                    const int close = text.indexOf(QLatin1Char('>'), i + 1);
                    if (close > i && close < end && close - i <= 300) {
                        i = close + 1;
                        continue;
                    }
                }
            }
            ++i;
            continue;
        }

        if (!isRunChar(ch)) {
            ++i;
            continue;
        }

        const int runStart = i;
        while (i < end && isRunChar(text.at(i))) {
            if (skipIndex < skips.size() && i >= skips[skipIndex].first
                && i < skips[skipIndex].second) {
                break;
            }
            ++i;
        }
        int tokenStart = runStart;
        int tokenEnd = i;
        while (tokenStart < tokenEnd && isApostrophe(text.at(tokenStart)))
            ++tokenStart;
        while (tokenEnd > tokenStart && isApostrophe(text.at(tokenEnd - 1)))
            --tokenEnd;
        if (tokenEnd - tokenStart < 2)
            continue;

        const QString token = text.mid(tokenStart, tokenEnd - tokenStart);
        bool hasDigitOrUnderscore = false;
        bool hasLatin = false;
        bool hasArabic = false;
        bool unsupported = false;
        bool internalUppercase = false;
        bool firstLetterSeen = false;
        for (const QChar tokenChar : token) {
            if (tokenChar.isDigit() || tokenChar == QLatin1Char('_')) {
                hasDigitOrUnderscore = true;
                break;
            }
            if (isApostrophe(tokenChar) || isMark(tokenChar))
                continue;
            if (isLatinScriptLetter(tokenChar)) {
                hasLatin = true;
                if (firstLetterSeen && tokenChar.isUpper()
                    && tokenChar.toLower() != tokenChar.toUpper()) {
                    internalUppercase = true;
                }
                firstLetterSeen = true;
            } else if (isArabicScriptLetter(tokenChar)) {
                hasArabic = true;
                firstLetterSeen = true;
            } else if (tokenChar.isLetter()) {
                unsupported = true;
                break;
            }
        }
        if (hasDigitOrUnderscore || unsupported || internalUppercase || (hasLatin && hasArabic))
            continue;

        const QString normalized = hasArabic ? normalizeArabic(token) : normalizeLatin(token);
        if (((hasLatin && normalized == QLatin1String("http"))
             || (hasLatin && normalized == QLatin1String("https"))
             || (hasLatin && normalized == QLatin1String("ftp")))
            && tokenEnd < end && text.mid(tokenEnd, 3) == QLatin1String("://")) {
            continue;
        }

        ScriptKind script = scriptForWord(token);
        if (script == ScriptOther)
            continue;
        const ScriptKind scriptForToken = script;
        if (candidatesForScript(scriptForToken).isEmpty())
            continue;
        tokens.append({ tokenStart, tokenEnd - tokenStart, token, scriptForToken });
    }

    QMap<int, QVector<int>> groups;
    for (int index = 0; index < tokens.size(); ++index) {
        const Token &token = tokens.at(index);
        if (!token.word.isEmpty())
            groups[token.script].append(index);
    }

    for (auto group = groups.cbegin(); group != groups.cend(); ++group) {
        const ScriptKind script = static_cast<ScriptKind>(group.key());
        const QVector<int> &indices = group.value();
        const QStringList candidates = candidatesForScript(script);
        if (candidates.isEmpty())
            continue;

        QString chosen;
        bool confident = false;
        if (m_preferred.compare(QLatin1String("auto"), Qt::CaseInsensitive) != 0) {
            for (const QString &candidate : candidates) {
                if (candidate.compare(m_preferred, Qt::CaseInsensitive) == 0) {
                    chosen = candidate;
                    break;
                }
            }
        }

        if (chosen.isEmpty()) {
            QStringList sampleWords;
            QSet<QString> seen;
            for (int index : indices) {
                const Token &token = tokens.at(index);
                const QString key = storedWordFor(token.word);
                if (seen.contains(key))
                    continue;
                seen.insert(key);
                sampleWords.append(token.word);
                if (sampleWords.size() >= 80)
                    break;
            }
            QMap<QString, int> scores;
            int bestScore = 0;
            for (const QString &candidate : candidates) {
                int recognized = 0;
                for (const QString &sample : sampleWords) {
                    if (isCorrectInLanguage(sample, candidate))
                        ++recognized;
                }
                scores.insert(candidate, recognized);
                bestScore = qMax(bestScore, recognized);
            }
            QStringList tied;
            for (const QString &candidate : candidates) {
                if (scores.value(candidate) == bestScore)
                    tied.append(candidate);
            }
            const QString fallback = defaultLanguageForScript(script, candidates);
            if (bestScore > 0) {
                const QString existing = m_detectedByScript.value(script);
                if (tied.contains(existing))
                    chosen = existing;
                else if (tied.contains(fallback))
                    chosen = fallback;
                else
                    chosen = tied.first();
                if (indices.size() >= 2 && bestScore > 0) {
                    m_detectedByScript.insert(script, chosen);
                    confident = true;
                }
            } else {
                chosen = m_detectedByScript.value(script, fallback);
            }
        } else {
            confident = true;
        }

        if (chosen.isEmpty())
            chosen = defaultLanguageForScript(script, candidates);
        const bool allowAnyCandidate = indices.size() <= 2 || !confident;
        for (int index : indices) {
            const Token &token = tokens.at(index);
            bool ok = isCorrectInLanguage(token.word, chosen);
            if (!ok && allowAnyCandidate) {
                for (const QString &candidate : candidates) {
                    if (candidate.compare(chosen, Qt::CaseInsensitive) == 0)
                        continue;
                    if (isCorrectInLanguage(token.word, candidate)) {
                        ok = true;
                        break;
                    }
                }
            }
            if (!ok)
                issues.append({ token.start, token.length, token.word });
        }
    }

    std::sort(issues.begin(), issues.end(), [](const Issue &left, const Issue &right) {
        return left.start < right.start;
    });
    return issues;
}

QStringList SpellChecker::suggestions(const QString &word,
                                      int limit,
                                      const QString &languageTag) const
{
    QStringList result;
    if (limit <= 0 || word.isEmpty())
        return result;
    QString tag = languageTag.trimmed();
    if (tag.isEmpty() || tag.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0) {
        tag = resolveLanguage(word, QString());
    }
    if (tag.isEmpty())
        return result;

    if (isBuiltinEnglishTag(tag) || isBuiltinArabicTag(tag)) {
        const bool arabic = isBuiltinArabicTag(tag);
        const QString normalized = arabic ? normalizeArabic(word) : normalizeLatin(word);
        const QStringList &list = arabic ? dictionaries().arabic : dictionaries().english;
        const int maxDistance = normalized.size() <= 3 ? 1 : 2;
        QVector<QPair<int, QString>> scored;
        for (const QString &candidate : list) {
            if (qAbs(candidate.size() - normalized.size()) > maxDistance)
                continue;
            if (candidate == normalized)
                continue;
            const int distance = editDistanceBounded(normalized, candidate, maxDistance);
            if (distance <= maxDistance)
                scored.append({ distance, candidate });
        }
        std::sort(scored.begin(), scored.end(), [](const auto &left, const auto &right) {
            if (left.first != right.first)
                return left.first < right.first;
            return left.second < right.second;
        });
        result.reserve(qMin(limit, scored.size()));
        for (const auto &entry : scored) {
            result.append(entry.second);
            if (result.size() >= limit)
                break;
        }
        return result;
    }

    if (languagePool().nativeTags.contains(tag.toLower()))
        result = SpellNative::suggest(word, tag, limit);
    return result;
}
