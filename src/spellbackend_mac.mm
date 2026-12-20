#include "spellbackend.h"

#import <AppKit/AppKit.h>
#include <QLocale>

namespace {

QString fromNSString(NSString *value)
{
    return value ? QString::fromUtf8([value UTF8String]) : QString();
}

NSString *toNSString(const QString &value)
{
    const QByteArray utf8 = value.toUtf8();
    return [NSString stringWithUTF8String:utf8.constData()];
}

QString languageDisplayName(const QString &tag)
{
    QLocale locale(QString(tag).replace(QLatin1Char('_'), QLatin1Char('-')));
    QString language = QLocale::languageToString(locale.language());
    if (language.isEmpty())
        return tag;
    const QString territory = QLocale::territoryToString(locale.territory());
    if (!territory.isEmpty() && locale.territory() != QLocale::AnyTerritory)
        return QStringLiteral("%1 (%2)").arg(language, territory);
    return language;
}

NSSpellChecker *sharedChecker()
{
    return [NSSpellChecker sharedSpellChecker];
}

} // namespace

namespace SpellNative {

bool available()
{
    return sharedChecker() != nil;
}

QVector<SpellLanguageInfo> languages()
{
    QVector<SpellLanguageInfo> result;
    NSArray<NSString *> *available = [sharedChecker() availableLanguages];
    for (NSString *tag in available) {
        const QString languageTag = fromNSString(tag);
        if (!languageTag.isEmpty())
            result.append({ languageTag, languageDisplayName(languageTag) });
    }
    return result;
}

bool check(const QString &word, const QString &tag)
{
    if (word.isEmpty())
        return true;
    NSString *nsWord = toNSString(word);
    NSString *nsLanguage = toNSString(tag);
    NSInteger wordCount = 0;
    const NSRange range = [sharedChecker() checkSpellingOfString:nsWord
                                                      startingAt:0
                                                        language:nsLanguage
                                                            wrap:NO
                                          inSpellDocumentWithTag:0
                                                       wordCount:&wordCount];
    return range.location == NSNotFound;
}

QStringList suggest(const QString &word, const QString &tag, int limit)
{
    QStringList result;
    if (word.isEmpty() || limit <= 0)
        return result;
    NSString *nsWord = toNSString(word);
    NSString *nsLanguage = toNSString(tag);
    NSArray<NSString *> *guesses =
        [sharedChecker() guessesForWordRange:NSMakeRange(0, nsWord.length)
                                    inString:nsWord
                                    language:nsLanguage
                      inSpellDocumentWithTag:0];
    for (NSString *guess in guesses) {
        if (result.size() >= limit)
            break;
        result.append(fromNSString(guess));
    }
    return result;
}

} // namespace SpellNative
