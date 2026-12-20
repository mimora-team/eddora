#include "appcontroller.h"

#include <QClipboard>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QFile>
#include <QGuiApplication>
#include <QRegularExpression>
#include <QSettings>
#include <QStringList>
#include <QSysInfo>
#include <QUrl>

#include <memory>

namespace {
constexpr int kMinFontSize = 11;
constexpr int kMaxFontSize = 24;

std::unique_ptr<QSettings> makeSettings()
{
    const QString testSettings = qEnvironmentVariable("EDDORA_TEST_SETTINGS");
    if (!testSettings.isEmpty())
        return std::make_unique<QSettings>(testSettings, QSettings::IniFormat);
    return std::make_unique<QSettings>(QStringLiteral("Eddora"), QStringLiteral("Eddora"));
}
} // namespace

AppController::AppController(QObject *parent)
    : QObject(parent)
{
    auto settings = makeSettings();
    m_dark = settings->value(QStringLiteral("theme"), QStringLiteral("dark")).toString() != QLatin1String("light");
    const QString legacyDir = settings->value(QStringLiteral("directionMode"), QStringLiteral("auto")).toString();
    const QString fallbackDir = (legacyDir == QLatin1String("auto") || legacyDir == QLatin1String("rtl")
                                 || legacyDir == QLatin1String("ltr"))
                                    ? legacyDir
                                    : QStringLiteral("auto");
    const QString editorDir = settings->value(QStringLiteral("editorDirectionMode"), fallbackDir).toString();
    if (editorDir == QLatin1String("auto") || editorDir == QLatin1String("rtl") || editorDir == QLatin1String("ltr"))
        m_editorDirectionMode = editorDir;
    const QString view = settings->value(QStringLiteral("viewMode"), QStringLiteral("split")).toString();
    if (view == QLatin1String("edit") || view == QLatin1String("split") || view == QLatin1String("preview"))
        m_viewMode = view;
    m_fontSize = qBound(kMinFontSize, settings->value(QStringLiteral("fontSize"), 15).toInt(), kMaxFontSize);
    m_editorWrap = settings->value(QStringLiteral("editorWrap"), true).toBool();
    m_syncScroll = settings->value(QStringLiteral("syncScroll"), false).toBool();
    m_spellCheck = settings->value(QStringLiteral("spellCheck"), true).toBool();
    const QString language = settings->value(QStringLiteral("spellLanguage"), QStringLiteral("auto")).toString().trimmed();
    if (!language.isEmpty())
        m_spellLanguage = language;
}

void AppController::setDark(bool value)
{
    if (m_dark == value)
        return;
    m_dark = value;
    makeSettings()->setValue(QStringLiteral("theme"), m_dark ? QStringLiteral("dark") : QStringLiteral("light"));
    emit darkChanged();
}

void AppController::setEditorDirectionMode(const QString &mode)
{
    if (mode != QLatin1String("auto") && mode != QLatin1String("rtl") && mode != QLatin1String("ltr"))
        return;
    if (m_editorDirectionMode == mode)
        return;
    m_editorDirectionMode = mode;
    makeSettings()->setValue(QStringLiteral("editorDirectionMode"), mode);
    emit editorDirectionModeChanged();
}

void AppController::setViewMode(const QString &mode)
{
    if (mode != QLatin1String("edit") && mode != QLatin1String("split") && mode != QLatin1String("preview"))
        return;
    if (m_viewMode == mode)
        return;
    m_viewMode = mode;
    makeSettings()->setValue(QStringLiteral("viewMode"), mode);
    emit viewModeChanged();
}

void AppController::setFontSize(int size)
{
    const int clamped = qBound(kMinFontSize, size, kMaxFontSize);
    if (m_fontSize == clamped)
        return;
    m_fontSize = clamped;
    makeSettings()->setValue(QStringLiteral("fontSize"), m_fontSize);
    emit fontSizeChanged();
}

void AppController::setEditorWrap(bool wrap)
{
    if (m_editorWrap == wrap)
        return;
    m_editorWrap = wrap;
    makeSettings()->setValue(QStringLiteral("editorWrap"), m_editorWrap);
    emit editorWrapChanged();
}

void AppController::setSyncScroll(bool sync)
{
    if (m_syncScroll == sync)
        return;
    m_syncScroll = sync;
    makeSettings()->setValue(QStringLiteral("syncScroll"), m_syncScroll);
    emit syncScrollChanged();
}

void AppController::setSpellCheck(bool enabled)
{
    if (m_spellCheck == enabled)
        return;
    m_spellCheck = enabled;
    makeSettings()->setValue(QStringLiteral("spellCheck"), m_spellCheck);
    emit spellCheckChanged();
}

void AppController::setSpellLanguage(const QString &tag)
{
    const QString normalized = tag.trimmed().isEmpty() ? QStringLiteral("auto") : tag.trimmed();
    if (m_spellLanguage == normalized)
        return;
    m_spellLanguage = normalized;
    makeSettings()->setValue(QStringLiteral("spellLanguage"), m_spellLanguage);
    emit spellLanguageChanged();
}

void AppController::toggleTheme()
{
    setDark(!m_dark);
}

void AppController::zoomIn()
{
    setFontSize(m_fontSize + 1);
}

void AppController::zoomOut()
{
    setFontSize(m_fontSize - 1);
}

void AppController::resetZoom()
{
    setFontSize(15);
}

void AppController::toggleWrap()
{
    setEditorWrap(!m_editorWrap);
}

void AppController::toggleSyncScroll()
{
    setSyncScroll(!m_syncScroll);
}

void AppController::toggleSpellCheck()
{
    setSpellCheck(!m_spellCheck);
}

QString AppController::iconSource(const QString &name, const QColor &color) const
{
    static const QRegularExpression validName(QStringLiteral("^[a-z0-9-]+$"));
    if (!validName.match(name).hasMatch())
        return QString();
    const QString hex = color.name(QColor::HexRgb);
    const QString key = name + QLatin1Char('|') + hex;
    const auto cached = m_iconCache.constFind(key);
    if (cached != m_iconCache.constEnd())
        return cached.value();
    QFile file(QStringLiteral(":/icons/%1.svg").arg(name));
    if (!file.open(QIODevice::ReadOnly))
        return QString();
    QByteArray svg = file.readAll();
    svg.replace("currentColor", hex.toLatin1());
    const QString url = QStringLiteral("data:image/svg+xml;base64,")
                        + QString::fromLatin1(svg.toBase64());
    m_iconCache.insert(key, url);
    return url;
}

void AppController::copyText(const QString &text, bool announce)
{
    if (QClipboard *clipboard = QGuiApplication::clipboard())
        clipboard->setText(text);
    if (announce)
        emit notifyRequested(tr("Copied to clipboard"));
}

QString AppController::diagnosticsText() const
{
    QString view = m_viewMode;
    if (view == QLatin1String("edit"))
        view = QStringLiteral("write");
    else if (view == QLatin1String("preview"))
        view = QStringLiteral("read");
    const QString version = QCoreApplication::applicationVersion();
    return QStringList{
        QStringLiteral("Eddora %1").arg(version.isEmpty() ? QStringLiteral("unknown") : version),
        QStringLiteral("OS: %1").arg(QSysInfo::prettyProductName()),
        QStringLiteral("Architecture: %1").arg(QSysInfo::currentCpuArchitecture()),
        QStringLiteral("Qt: %1").arg(QString::fromLatin1(qVersion())),
        QStringLiteral("Theme: %1").arg(m_dark ? QStringLiteral("dark") : QStringLiteral("light")),
        QStringLiteral("View: %1").arg(view),
        QStringLiteral("Editor direction: %1").arg(m_editorDirectionMode),
    }.join(QLatin1Char('\n'));
}

void AppController::openUrl(const QString &rawUrl)
{
    const QString trimmed = rawUrl.trimmed();
    if (trimmed.isEmpty())
        return;
    if (trimmed.startsWith(QLatin1Char('#'))) {
        emit notifyRequested(tr("Heading links are not supported yet"));
        return;
    }

    QUrl url(trimmed);
    if (url.scheme().isEmpty())
        url = QUrl::fromUserInput(trimmed);
    const QString scheme = url.scheme().toLower();
    const bool allowed = scheme == QLatin1String("http") || scheme == QLatin1String("https")
                         || scheme == QLatin1String("mailto") || scheme == QLatin1String("ftp")
                         || scheme == QLatin1String("ftps") || scheme == QLatin1String("tel");
    if (!allowed) {
        emit notifyRequested(tr("This link type can't be opened for safety reasons"));
        return;
    }
    if (!QDesktopServices::openUrl(url))
        emit notifyRequested(tr("Could not open the link"));
}

QVariantMap AppController::windowState() const
{
    auto settings = makeSettings();
    QVariantMap state;
    state.insert(QStringLiteral("width"), settings->value(QStringLiteral("windowWidth"), 0).toInt());
    state.insert(QStringLiteral("height"), settings->value(QStringLiteral("windowHeight"), 0).toInt());
    state.insert(QStringLiteral("maximized"), settings->value(QStringLiteral("windowMaximized"), false).toBool());
    return state;
}

void AppController::saveWindowState(int width, int height, bool maximized)
{
    if (width <= 0 || height <= 0)
        return;
    auto settings = makeSettings();
    settings->setValue(QStringLiteral("windowWidth"), width);
    settings->setValue(QStringLiteral("windowHeight"), height);
    settings->setValue(QStringLiteral("windowMaximized"), maximized);
}
