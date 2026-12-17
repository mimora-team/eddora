#pragma once

#include <QObject>
#include <QStringList>

// Persisted application preferences and small desktop helpers.
class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY darkChanged)
    Q_PROPERTY(QString editorDirectionMode READ editorDirectionMode WRITE setEditorDirectionMode NOTIFY editorDirectionModeChanged)
    Q_PROPERTY(QString previewDirectionMode READ previewDirectionMode WRITE setPreviewDirectionMode NOTIFY previewDirectionModeChanged)
    Q_PROPERTY(QString viewMode READ viewMode WRITE setViewMode NOTIFY viewModeChanged)
    Q_PROPERTY(int fontSize READ fontSize WRITE setFontSize NOTIFY fontSizeChanged)
    Q_PROPERTY(bool editorWrap READ editorWrap WRITE setEditorWrap NOTIFY editorWrapChanged)

public:
    explicit AppController(QObject *parent = nullptr);

    bool dark() const { return m_dark; }
    void setDark(bool value);

    QString editorDirectionMode() const { return m_editorDirectionMode; }
    void setEditorDirectionMode(const QString &mode);

    QString previewDirectionMode() const { return m_previewDirectionMode; }
    void setPreviewDirectionMode(const QString &mode);

    QString viewMode() const { return m_viewMode; }
    void setViewMode(const QString &mode);

    int fontSize() const { return m_fontSize; }
    void setFontSize(int size);

    bool editorWrap() const { return m_editorWrap; }
    void setEditorWrap(bool wrap);

    Q_INVOKABLE void toggleTheme();
    Q_INVOKABLE void zoomIn();
    Q_INVOKABLE void zoomOut();
    Q_INVOKABLE void resetZoom();
    Q_INVOKABLE void toggleWrap();

    Q_INVOKABLE void copyText(const QString &text, bool announce = true);
    Q_INVOKABLE void openUrl(const QString &url);

signals:
    void darkChanged();
    void editorDirectionModeChanged();
    void previewDirectionModeChanged();
    void viewModeChanged();
    void fontSizeChanged();
    void editorWrapChanged();
    void notifyRequested(const QString &message);

private:
    bool m_dark = true;
    QString m_editorDirectionMode = QStringLiteral("auto");
    QString m_previewDirectionMode = QStringLiteral("auto");
    QString m_viewMode = QStringLiteral("split");
    int m_fontSize = 15;
    bool m_editorWrap = true;
};
