#pragma once

#include <QObject>
#include <QPoint>
#include <QPointer>
#include <QTimer>
#include <QVariantMap>
#include <QVector>
#include <QVariantList>

class QQuickTextDocument;
class QTextDocument;
class MarkdownHighlighter;

// Connects the QML TextArea's QTextDocument to the Markdown highlighter and
// configures its base text direction.
class EditorBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int spellingCount READ spellingCount NOTIFY spellingCountChanged)
    Q_PROPERTY(QVariantList spellLanguages READ spellLanguages CONSTANT)

public:
    explicit EditorBridge(QObject *parent = nullptr);

    int spellingCount() const { return m_spellingCount; }
    QVariantList spellLanguages() const;

    Q_INVOKABLE void attach(QQuickTextDocument *quickDocument, const QVariantMap &palette,
                            const QString &monoFamily);
    Q_INVOKABLE void setPalette(const QVariantMap &palette);
    Q_INVOKABLE void setRtl(bool rtl);
    Q_INVOKABLE void setBasePixelSize(int pixelSize);
    Q_INVOKABLE void setSpellCheck(bool enabled);
    Q_INVOKABLE void setSpellLanguage(const QString &tag);
    Q_INVOKABLE QVariantMap spellingInfoAt(int position) const;
    Q_INVOKABLE bool replaceTextRange(int start, int length, const QString &replacement);
    Q_INVOKABLE void ignoreSpellingWord(const QString &word);
    Q_INVOKABLE void addSpellingWord(const QString &word);
    Q_INVOKABLE void refreshLayout();
    Q_INVOKABLE void clearUndoHistory();
    Q_INVOKABLE QPoint cursorLineColumn(int position) const;
    Q_INVOKABLE int positionForLine(int line) const;
    Q_INVOKABLE QVariantMap listEnterAction(const QString &line, int cursorColumn) const;
    Q_INVOKABLE QString toggleTaskInLine(const QString &line) const;
    Q_INVOKABLE QVariantMap findMatches(const QString &text,
                                        const QString &query,
                                        const QString &replacement,
                                        bool caseSensitive,
                                        bool wholeWord,
                                        bool regex) const;
    Q_INVOKABLE int applyReplacements(const QVariantList &replacements);

signals:
    void spellingCountChanged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    struct FenceState {
        quint8 kind = 0; // 0 = none, 1 = backtick, 2 = tilde
        int run = 0;

        bool operator==(const FenceState &other) const
        {
            return kind == other.kind && run == other.run;
        }
        bool operator!=(const FenceState &other) const { return !(*this == other); }
    };

    void applyDirection();
    void scheduleBlockDirections();
    void queueDirectionUpdate(bool full);
    void applyBlockDirections(bool full, int fromPosition, int toPosition);
    void restoreMouseSelectionMode();

    QPointer<QTextDocument> m_document;
    QPointer<MarkdownHighlighter> m_highlighter;
    QPointer<QObject> m_editorObject;
    QTimer m_directionTimer;
    bool m_rtl = false;
    bool m_spellCheckEnabled = true;
    QString m_spellLanguage = QStringLiteral("auto");
    int m_spellingCount = 0;
    bool m_applyingBlockFormats = false;
    bool m_wordSelectionOverride = false;
    bool m_hasPendingChange = false;
    bool m_fullDirectionRefresh = false;
    int m_pendingFrom = 0;
    int m_pendingTo = 0;
    QVector<FenceState> m_fenceStates;
};
