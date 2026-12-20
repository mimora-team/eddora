#include "spellchecker.h"

#include <QFile>
#include <QSet>

#include <algorithm>
#include <functional>

namespace {

struct Dictionaries {
    QStringList english;
    QStringList arabic;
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

const Dictionaries &dictionaries()
{
    static const Dictionaries data = []() {
        Dictionaries result;
        result.english = loadWords(QStringLiteral(":/dictionaries/en.txt"),
                                   [](const QString &word) { return word.toLower(); });
        result.arabic = loadWords(QStringLiteral(":/dictionaries/ar.txt"),
                                  [](const QString &word) {
                                      // Mirror SpellChecker::normalizeArabic without
                                      // needing an instance.
                                      QString out;
                                      out.reserve(word.size());
                                      for (const QChar ch : word) {
                                          const ushort u = ch.unicode();
                                          if (u == 0x0640)
                                              continue;
                                          if ((u >= 0x064B && u <= 0x065F) || u == 0x0670
                                              || (u >= 0x06D6 && u <= 0x06ED)) {
                                              continue;
                                          }
                                          QChar mapped = ch;
                                          if (u == 0x0622 || u == 0x0623 || u == 0x0625
                                              || u == 0x0671 || u == 0x0672 || u == 0x0673) {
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
        result.english.append(allowed);
        std::sort(result.english.begin(), result.english.end());
        result.english.erase(std::unique(result.english.begin(), result.english.end()),
                             result.english.end());
        // Arabic brand and Markdown transliterations (already normalised).
        const QStringList allowedArabic = {
            QStringLiteral("ادورا"), QStringLiteral("ماركداون"), QStringLiteral("اكواد"),
        };
        result.arabic.append(allowedArabic);
        std::sort(result.arabic.begin(), result.arabic.end());
        result.arabic.erase(std::unique(result.arabic.begin(), result.arabic.end()),
                            result.arabic.end());
        return result;
    }();
    return data;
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
    // Force the dictionaries to load on first use.
    dictionaries();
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
    QString normalized = word.toLower();
    for (QChar &ch : normalized) {
        if (ch == QChar(0x2019))
            ch = QLatin1Char('\'');
    }
    return normalized;
}

QString SpellChecker::normalizeArabic(const QString &word)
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

bool SpellChecker::isCorrectLatin(const QString &normalized) const
{
    const QStringList &english = dictionaries().english;
    if (binaryContains(english, normalized))
        return true;
    if (!normalized.contains(QLatin1Char('\'')))
        return false;

    // Possessives and contractions.
    auto simpleCorrect = [&english](const QString &word) {
        return binaryContains(english, word);
    };
    if (normalized.endsWith(QLatin1String("'s")) && simpleCorrect(normalized.left(normalized.size() - 2)))
        return true;
    if (normalized.endsWith(QLatin1Char('\'')) && simpleCorrect(normalized.left(normalized.size() - 1)))
        return true;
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
    // Names such as o'clock and ma'am where the apostrophe is internal.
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

bool SpellChecker::isCorrect(const QString &word) const
{
    if (word.isEmpty())
        return true;
    bool hasLatin = false;
    bool hasArabic = false;
    for (const QChar ch : word) {
        if (isApostrophe(ch) || isMark(ch))
            continue;
        if (isLatinScriptLetter(ch))
            hasLatin = true;
        else if (isArabicScriptLetter(ch))
            hasArabic = true;
        else if (ch.isLetter())
            return true; // Unsupported script: never flag.
    }
    if (hasLatin && hasArabic)
        return true;
    if (hasLatin)
        return isCorrectLatin(normalizeLatin(word));
    if (hasArabic)
        return isCorrectArabic(normalizeArabic(word));
    return true;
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

    int i = start;
    while (i < end) {
        if (jumpSkip(i))
            continue;

        const QChar ch = text.at(i);
        if (ch == QLatin1Char('<')) {
            // Skip HTML tags and autolinks such as <https://example.com>.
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

        // Bare URLs and protocol fragments are technical content, not prose.
        const QString normalized = hasArabic ? normalizeArabic(token) : normalizeLatin(token);
        if (((hasLatin && normalized == QLatin1String("http"))
             || (hasLatin && normalized == QLatin1String("https"))
             || (hasLatin && normalized == QLatin1String("ftp")))
            && tokenEnd < end && text.mid(tokenEnd, 3) == QLatin1String("://")) {
            continue;
        }

        if (!isCorrect(token)) {
            issues.append({ tokenStart, tokenEnd - tokenStart, token });
        }
    }
    return issues;
}

QStringList SpellChecker::suggestions(const QString &word, int limit) const
{
    QStringList result;
    if (limit <= 0 || word.isEmpty())
        return result;
    bool hasArabic = false;
    for (const QChar ch : word) {
        if (isArabicScriptLetter(ch)) {
            hasArabic = true;
            break;
        }
    }
    const QString normalized = hasArabic ? normalizeArabic(word) : normalizeLatin(word);
    const QStringList &list = hasArabic ? dictionaries().arabic : dictionaries().english;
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
