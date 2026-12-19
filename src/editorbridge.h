#pragma once

#include <QObject>
#include <QPointer>
#include <QTimer>
#include <QVariantMap>

class QQuickTextDocument;
class QTextDocument;
class MarkdownHighlighter;

// Connects the QML TextArea's QTextDocument to the Markdown highlighter and
// configures its base text direction.
class EditorBridge : public QObject
{
    Q_OBJECT

public:
    explicit EditorBridge(QObject *parent = nullptr);

    Q_INVOKABLE void attach(QQuickTextDocument *quickDocument, const QVariantMap &palette,
                            const QString &monoFamily);
    Q_INVOKABLE void setPalette(const QVariantMap &palette);
    Q_INVOKABLE void setRtl(bool rtl);
    Q_INVOKABLE void setBasePixelSize(int pixelSize);
    Q_INVOKABLE void refreshLayout();
    Q_INVOKABLE void clearUndoHistory();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void applyDirection();
    void scheduleBlockDirections();
    void applyBlockDirections();
    void restoreMouseSelectionMode();

    QPointer<QTextDocument> m_document;
    QPointer<MarkdownHighlighter> m_highlighter;
    QPointer<QObject> m_editorObject;
    QTimer m_directionTimer;
    bool m_rtl = false;
    bool m_applyingBlockFormats = false;
    bool m_wordSelectionOverride = false;
};
