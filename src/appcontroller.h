#pragma once

#include <QObject>
#include <QStringList>
#include <QVariantMap>

class QWindow;

// Persisted application preferences and small desktop helpers.
class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY darkChanged)
    Q_PROPERTY(QString editorDirectionMode READ editorDirectionMode WRITE setEditorDirectionMode NOTIFY editorDirectionModeChanged)
    Q_PROPERTY(QString viewMode READ viewMode WRITE setViewMode NOTIFY viewModeChanged)
    Q_PROPERTY(int fontSize READ fontSize WRITE setFontSize NOTIFY fontSizeChanged)
    Q_PROPERTY(bool editorWrap READ editorWrap WRITE setEditorWrap NOTIFY editorWrapChanged)
    Q_PROPERTY(bool syncScroll READ syncScroll WRITE setSyncScroll NOTIFY syncScrollChanged)
    Q_PROPERTY(int safeAreaTop READ safeAreaTop NOTIFY safeAreaChanged)
    Q_PROPERTY(int safeAreaBottom READ safeAreaBottom NOTIFY safeAreaChanged)
    Q_PROPERTY(int safeAreaLeft READ safeAreaLeft NOTIFY safeAreaChanged)
    Q_PROPERTY(int safeAreaRight READ safeAreaRight NOTIFY safeAreaChanged)

public:
    explicit AppController(QObject *parent = nullptr);

    bool dark() const { return m_dark; }
    void setDark(bool value);

    QString editorDirectionMode() const { return m_editorDirectionMode; }
    void setEditorDirectionMode(const QString &mode);

    QString viewMode() const { return m_viewMode; }
    void setViewMode(const QString &mode);

    int fontSize() const { return m_fontSize; }
    void setFontSize(int size);

    bool editorWrap() const { return m_editorWrap; }
    void setEditorWrap(bool wrap);

    bool syncScroll() const { return m_syncScroll; }
    void setSyncScroll(bool sync);

    int safeAreaTop() const { return m_safeTop; }
    int safeAreaBottom() const { return m_safeBottom; }
    int safeAreaLeft() const { return m_safeLeft; }
    int safeAreaRight() const { return m_safeRight; }

    void attachWindow(QWindow *window);

    Q_INVOKABLE void toggleTheme();
    Q_INVOKABLE void zoomIn();
    Q_INVOKABLE void zoomOut();
    Q_INVOKABLE void resetZoom();
    Q_INVOKABLE void toggleWrap();
    Q_INVOKABLE void toggleSyncScroll();

    Q_INVOKABLE void copyText(const QString &text, bool announce = true);
    Q_INVOKABLE void openUrl(const QString &url);
    Q_INVOKABLE QVariantMap windowState() const;
    Q_INVOKABLE void saveWindowState(int width, int height, bool maximized);

signals:
    void darkChanged();
    void editorDirectionModeChanged();
    void viewModeChanged();
    void fontSizeChanged();
    void editorWrapChanged();
    void syncScrollChanged();
    void safeAreaChanged();
    void notifyRequested(const QString &message);

private:
    void setSafeArea(int top, int bottom, int left, int right);

    bool m_dark = true;
    QString m_editorDirectionMode = QStringLiteral("auto");
    QString m_viewMode = QStringLiteral("split");
    int m_fontSize = 15;
    bool m_editorWrap = true;
    bool m_syncScroll = false;
    int m_safeTop = 0;
    int m_safeBottom = 0;
    int m_safeLeft = 0;
    int m_safeRight = 0;
};
