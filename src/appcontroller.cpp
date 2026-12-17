#include "appcontroller.h"

#include <QClipboard>
#include <QDesktopServices>
#include <QGuiApplication>
#include <QSettings>
#include <QUrl>

#include <memory>

namespace {
constexpr int kMinFontSize = 11;
constexpr int kMaxFontSize = 24;

std::unique_ptr<QSettings> makeSettings()
{
    const QString testSettings = qEnvironmentVariable("MARKDOWER_TEST_SETTINGS");
    if (!testSettings.isEmpty())
        return std::make_unique<QSettings>(testSettings, QSettings::IniFormat);
    return std::make_unique<QSettings>(QStringLiteral("Markdower"), QStringLiteral("Markdower"));
}
} // namespace

AppController::AppController(QObject *parent)
    : QObject(parent)
{
    auto settings = makeSettings();
    m_dark = settings->value(QStringLiteral("theme"), QStringLiteral("dark")).toString() != QLatin1String("light");
    const QString dir = settings->value(QStringLiteral("directionMode"), QStringLiteral("auto")).toString();
    if (dir == QLatin1String("auto") || dir == QLatin1String("rtl") || dir == QLatin1String("ltr"))
        m_directionMode = dir;
    const QString view = settings->value(QStringLiteral("viewMode"), QStringLiteral("split")).toString();
    if (view == QLatin1String("edit") || view == QLatin1String("split") || view == QLatin1String("preview"))
        m_viewMode = view;
    m_fontSize = qBound(kMinFontSize, settings->value(QStringLiteral("fontSize"), 15).toInt(), kMaxFontSize);
    m_editorWrap = settings->value(QStringLiteral("editorWrap"), true).toBool();
}

void AppController::setDark(bool value)
{
    if (m_dark == value)
        return;
    m_dark = value;
    makeSettings()->setValue(QStringLiteral("theme"), m_dark ? QStringLiteral("dark") : QStringLiteral("light"));
    emit darkChanged();
}

void AppController::setDirectionMode(const QString &mode)
{
    if (mode != QLatin1String("auto") && mode != QLatin1String("rtl") && mode != QLatin1String("ltr"))
        return;
    if (m_directionMode == mode)
        return;
    m_directionMode = mode;
    makeSettings()->setValue(QStringLiteral("directionMode"), mode);
    emit directionModeChanged();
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

void AppController::toggleTheme()
{
    setDark(!m_dark);
}

void AppController::cycleDirection()
{
    if (m_directionMode == QLatin1String("auto"))
        setDirectionMode(QStringLiteral("rtl"));
    else if (m_directionMode == QLatin1String("rtl"))
        setDirectionMode(QStringLiteral("ltr"));
    else
        setDirectionMode(QStringLiteral("auto"));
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

void AppController::copyText(const QString &text, bool announce)
{
    if (QClipboard *clipboard = QGuiApplication::clipboard())
        clipboard->setText(text);
    if (announce)
        emit notifyRequested(tr("Copied to clipboard"));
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
