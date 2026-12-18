#include "appcontroller.h"

#include <QClipboard>
#include <QDesktopServices>
#include <QGuiApplication>
#include <QMargins>
#include <QSettings>
#include <QUrl>
#include <QWindow>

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

void AppController::attachWindow(QWindow *window)
{
    if (!window)
        return;
#if QT_VERSION >= QT_VERSION_CHECK(6, 9, 0)
    const auto update = [this](const QMargins &margins) {
        setSafeArea(margins.top(), margins.bottom(), margins.left(), margins.right());
    };
    update(window->safeAreaMargins());
    connect(window, &QWindow::safeAreaMarginsChanged, this, [this, window, update]() {
        update(window->safeAreaMargins());
    });
#else
    Q_UNUSED(window);
#endif
}

void AppController::setSafeArea(int top, int bottom, int left, int right)
{
    if (m_safeTop == top && m_safeBottom == bottom && m_safeLeft == left && m_safeRight == right)
        return;
    m_safeTop = top;
    m_safeBottom = bottom;
    m_safeLeft = left;
    m_safeRight = right;
    emit safeAreaChanged();
}
