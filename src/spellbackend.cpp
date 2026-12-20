#include "spellbackend.h"

#include <QLocale>
#include <QSet>

#include <utility>

#ifdef Q_OS_WIN
#include <windows.h>
#include <objbase.h>
#include <spellcheck.h>

#include <QHash>

namespace {

const GUID kClsidSpellCheckerFactory = {
    0x7ab36653, 0x1796, 0x484b, { 0xbd, 0xfa, 0xe7, 0x4f, 0x1d, 0xb7, 0xc1, 0xdc }
};
const GUID kIidISpellCheckerFactory = {
    0x8e018a9d, 0x2415, 0x4677, { 0xbf, 0x08, 0x79, 0x4e, 0xa6, 0x1f, 0x94, 0xbb }
};

QString languageDisplayName(const QString &tag)
{
    const QLocale locale(tag);
    QString language = QLocale::languageToString(locale.language());
    if (language.isEmpty())
        return tag;
    const QString territory = QLocale::territoryToString(locale.territory());
    if (!territory.isEmpty() && locale.territory() != QLocale::AnyTerritory)
        return QStringLiteral("%1 (%2)").arg(language, territory);
    return language;
}

class WindowsSpellBackend
{
public:
    WindowsSpellBackend()
    {
        const HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_comInitialized = SUCCEEDED(comResult);
        const HRESULT hr = CoCreateInstance(kClsidSpellCheckerFactory, nullptr,
                                            CLSCTX_INPROC_SERVER, kIidISpellCheckerFactory,
                                            reinterpret_cast<void **>(&m_factory));
        if (FAILED(hr) || !m_factory)
            return;

        IEnumString *languages = nullptr;
        if (FAILED(m_factory->get_SupportedLanguages(&languages)) || !languages)
            return;
        LPOLESTR item = nullptr;
        while (languages->Next(1, &item, nullptr) == S_OK) {
            if (item) {
                const QString tag = QString::fromWCharArray(item);
                CoTaskMemFree(item);
                item = nullptr;
                if (!tag.isEmpty() && !m_nativeTags.contains(tag.toLower())) {
                    m_nativeTags.insert(tag.toLower());
                    m_languages.append({ tag, languageDisplayName(tag) });
                }
            }
        }
        languages->Release();
    }

    ~WindowsSpellBackend()
    {
        for (ISpellChecker *checker : std::as_const(m_checkers)) {
            if (checker)
                checker->Release();
        }
        m_checkers.clear();
        if (m_factory)
            m_factory->Release();
        if (m_comInitialized)
            CoUninitialize();
    }

    bool available() const { return m_factory && !m_languages.isEmpty(); }

    QVector<SpellLanguageInfo> languages() const { return m_languages; }

    ISpellChecker *checkerFor(const QString &tag)
    {
        if (!m_factory)
            return nullptr;
        const QString key = tag.toLower();
        const auto existing = m_checkers.constFind(key);
        if (existing != m_checkers.constEnd())
            return existing.value();

        ISpellChecker *checker = nullptr;
        const HRESULT hr = m_factory->CreateSpellChecker(
            reinterpret_cast<LPCWSTR>(tag.utf16()), &checker);
        if (FAILED(hr) || !checker)
            return nullptr;
        m_checkers.insert(key, checker);
        return checker;
    }

    bool check(const QString &word, const QString &tag)
    {
        if (word.isEmpty())
            return true;
        ISpellChecker *checker = checkerFor(tag);
        if (!checker)
            return false;
        IEnumSpellingError *errors = nullptr;
        const HRESULT hr = checker->Check(reinterpret_cast<LPCWSTR>(word.utf16()), &errors);
        if (FAILED(hr) || !errors)
            return true;
        ISpellingError *error = nullptr;
        const bool hasError = errors->Next(&error) == S_OK && error != nullptr;
        if (error)
            error->Release();
        errors->Release();
        return !hasError;
    }

    QStringList suggest(const QString &word, const QString &tag, int limit)
    {
        QStringList result;
        if (word.isEmpty() || limit <= 0)
            return result;
        ISpellChecker *checker = checkerFor(tag);
        if (!checker)
            return result;
        IEnumString *suggestions = nullptr;
        const HRESULT hr = checker->Suggest(reinterpret_cast<LPCWSTR>(word.utf16()),
                                            &suggestions);
        if (FAILED(hr) || !suggestions)
            return result;
        LPOLESTR item = nullptr;
        while (result.size() < limit && suggestions->Next(1, &item, nullptr) == S_OK) {
            if (item) {
                result.append(QString::fromWCharArray(item));
                CoTaskMemFree(item);
                item = nullptr;
            }
        }
        suggestions->Release();
        return result;
    }

private:
    bool m_comInitialized = false;
    ISpellCheckerFactory *m_factory = nullptr;
    QVector<SpellLanguageInfo> m_languages;
    QSet<QString> m_nativeTags;
    QHash<QString, ISpellChecker *> m_checkers;
};

WindowsSpellBackend &backend()
{
    static WindowsSpellBackend instance;
    return instance;
}

} // namespace

namespace SpellNative {

bool available()
{
    return backend().available();
}

QVector<SpellLanguageInfo> languages()
{
    return backend().languages();
}

bool check(const QString &word, const QString &tag)
{
    return backend().check(word, tag);
}

QStringList suggest(const QString &word, const QString &tag, int limit)
{
    return backend().suggest(word, tag, limit);
}

} // namespace SpellNative

#elif defined(Q_OS_LINUX)

#include <QLibrary>
#include <sys/types.h>

#include <QHash>

namespace {

using EnchantBroker = struct _EnchantBroker;
using EnchantDict = struct _EnchantDict;
using EnchantDictDescribeFn = void (*)(const char *const, const char *const, const char *const,
                                       const char *const, void *);
using EnchantInitFn = EnchantBroker *(*)(void);
using EnchantFreeBrokerFn = void (*)(EnchantBroker *);
using EnchantListDictsFn = void (*)(EnchantBroker *, EnchantDictDescribeFn, void *);
using EnchantRequestDictFn = EnchantDict *(*)(EnchantBroker *, const char *const);
using EnchantFreeDictFn = void (*)(EnchantBroker *, EnchantDict *);
using EnchantCheckFn = int (*)(EnchantDict *, const char *const, ssize_t);
using EnchantSuggestFn = char **(*)(EnchantDict *, const char *const, ssize_t, size_t *);
using EnchantFreeStringListFn = void (*)(EnchantDict *, char **);

QString languageDisplayName(const QString &tag)
{
    const QLocale locale(tag);
    QString language = QLocale::languageToString(locale.language());
    if (language.isEmpty())
        return tag;
    const QString territory = QLocale::territoryToString(locale.territory());
    if (!territory.isEmpty() && locale.territory() != QLocale::AnyTerritory)
        return QStringLiteral("%1 (%2)").arg(language, territory);
    return language;
}

class EnchantBackend
{
public:
    EnchantBackend()
    {
        const QStringList candidates = {
            QStringLiteral("libenchant-2.so.2"),
            QStringLiteral("libenchant-2.so"),
            QStringLiteral("libenchant.so.1"),
        };
        for (const QString &candidate : candidates) {
            m_library.setFileName(candidate);
            if (!m_library.load())
                continue;
            if (!resolveAll()) {
                m_library.unload();
                continue;
            }
            m_broker = m_init();
            if (!m_broker) {
                m_library.unload();
                continue;
            }
            m_listDicts(m_broker, &EnchantBackend::describeCallback, this);
            if (!m_languages.isEmpty())
                return;
            m_freeBroker(m_broker);
            m_broker = nullptr;
            m_library.unload();
        }
    }

    ~EnchantBackend()
    {
        for (EnchantDict *dict : std::as_const(m_dicts)) {
            if (dict && m_freeDict)
                m_freeDict(m_broker, dict);
        }
        m_dicts.clear();
        if (m_broker && m_freeBroker)
            m_freeBroker(m_broker);
        if (m_library.isLoaded())
            m_library.unload();
    }

    bool available() const { return m_broker && !m_languages.isEmpty(); }
    QVector<SpellLanguageInfo> languages() const { return m_languages; }

    bool check(const QString &word, const QString &tag)
    {
        if (word.isEmpty())
            return true;
        EnchantDict *dict = dictFor(tag);
        if (!dict)
            return false;
        const QByteArray utf8 = word.toUtf8();
        return m_check(dict, utf8.constData(), static_cast<ssize_t>(utf8.size())) == 0;
    }

    QStringList suggest(const QString &word, const QString &tag, int limit)
    {
        QStringList result;
        if (word.isEmpty() || limit <= 0)
            return result;
        EnchantDict *dict = dictFor(tag);
        if (!dict)
            return result;
        const QByteArray utf8 = word.toUtf8();
        size_t count = 0;
        char **suggestions = m_suggest(dict, utf8.constData(),
                                       static_cast<ssize_t>(utf8.size()), &count);
        if (!suggestions)
            return result;
        for (size_t i = 0; suggestions[i] && result.size() < limit; ++i)
            result.append(QString::fromUtf8(suggestions[i]));
        if (m_freeStringList)
            m_freeStringList(dict, suggestions);
        return result;
    }

private:
    template <typename Fn>
    bool resolve(Fn &fn, const char *name)
    {
        fn = reinterpret_cast<Fn>(m_library.resolve(name));
        return fn != nullptr;
    }

    bool resolveAll()
    {
        return resolve(m_init, "enchant_broker_init")
               && resolve(m_freeBroker, "enchant_broker_free")
               && resolve(m_listDicts, "enchant_broker_list_dicts")
               && resolve(m_requestDict, "enchant_broker_request_dict")
               && resolve(m_freeDict, "enchant_broker_free_dict")
               && resolve(m_check, "enchant_dict_check")
               && resolve(m_suggest, "enchant_dict_suggest")
               && resolve(m_freeStringList, "enchant_dict_free_string_list");
    }

    static void describeCallback(const char *const tag, const char *const name,
                                 const char *const, const char *const, void *userData)
    {
        auto *self = static_cast<EnchantBackend *>(userData);
        if (!self || !tag || !*tag)
            return;
        const QString languageTag = QString::fromUtf8(tag);
        const QString lower = languageTag.toLower();
        if (self->m_seenTags.contains(lower))
            return;
        self->m_seenTags.insert(lower);
        self->m_languages.append(
            { languageTag, languageDisplayName(languageTag) });
    }

    EnchantDict *dictFor(const QString &tag)
    {
        if (!m_broker || !m_requestDict)
            return nullptr;
        const QString key = tag.toLower();
        const auto existing = m_dicts.constFind(key);
        if (existing != m_dicts.constEnd())
            return existing.value();
        const QByteArray utf8 = tag.toUtf8();
        EnchantDict *dict = m_requestDict(m_broker, utf8.constData());
        if (dict)
            m_dicts.insert(key, dict);
        return dict;
    }

    QLibrary m_library;
    EnchantInitFn m_init = nullptr;
    EnchantFreeBrokerFn m_freeBroker = nullptr;
    EnchantListDictsFn m_listDicts = nullptr;
    EnchantRequestDictFn m_requestDict = nullptr;
    EnchantFreeDictFn m_freeDict = nullptr;
    EnchantCheckFn m_check = nullptr;
    EnchantSuggestFn m_suggest = nullptr;
    EnchantFreeStringListFn m_freeStringList = nullptr;
    EnchantBroker *m_broker = nullptr;
    QVector<SpellLanguageInfo> m_languages;
    QSet<QString> m_seenTags;
    QHash<QString, EnchantDict *> m_dicts;
};

EnchantBackend &backend()
{
    static EnchantBackend instance;
    return instance;
}

} // namespace

namespace SpellNative {

bool available()
{
    return backend().available();
}

QVector<SpellLanguageInfo> languages()
{
    return backend().languages();
}

bool check(const QString &word, const QString &tag)
{
    return backend().check(word, tag);
}

QStringList suggest(const QString &word, const QString &tag, int limit)
{
    return backend().suggest(word, tag, limit);
}

} // namespace SpellNative

#else

namespace SpellNative {

bool available()
{
    return false;
}

QVector<SpellLanguageInfo> languages()
{
    return {};
}

bool check(const QString &, const QString &)
{
    return false;
}

QStringList suggest(const QString &, const QString &, int)
{
    return {};
}

} // namespace SpellNative

#endif
