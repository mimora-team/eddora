#pragma once

#include <QObject>
#include <QStringList>
#include <QUrl>
#include <QVariantList>
#include <QVector>

// Owns the open Markdown tabs, active-document state, file I/O, recent files
// and document stats. Every document-facing property refers to the active tab,
// while `tabs` exposes a lightweight snapshot for the tab strip.
class DocumentController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text NOTIFY textChanged)
    Q_PROPERTY(QString filePath READ filePath NOTIFY fileInfoChanged)
    Q_PROPERTY(QString fileName READ fileName NOTIFY fileInfoChanged)
    Q_PROPERTY(QUrl fileUrl READ fileUrl NOTIFY fileInfoChanged)
    Q_PROPERTY(QUrl folderUrl READ folderUrl NOTIFY fileInfoChanged)
    Q_PROPERTY(bool dirty READ dirty NOTIFY dirtyChanged)
    Q_PROPERTY(bool autoRtl READ autoRtl NOTIFY statsChanged)
    Q_PROPERTY(int wordCount READ wordCount NOTIFY statsChanged)
    Q_PROPERTY(int charCount READ charCount NOTIFY statsChanged)
    Q_PROPERTY(int lineCount READ lineCount NOTIFY statsChanged)
    Q_PROPERTY(QStringList recentFiles READ recentFiles NOTIFY recentFilesChanged)
    Q_PROPERTY(QVariantList tabs READ tabs NOTIFY tabsChanged)
    Q_PROPERTY(int currentTab READ currentTab NOTIFY currentTabChanged)
    Q_PROPERTY(int tabCount READ tabCount NOTIFY tabsChanged)
    Q_PROPERTY(int dirtyTabCount READ dirtyTabCount NOTIFY tabsChanged)

public:
    explicit DocumentController(QObject *parent = nullptr);

    QString text() const;
    QString filePath() const;
    QString fileName() const;
    QUrl fileUrl() const;
    QUrl folderUrl() const;
    bool dirty() const;
    bool autoRtl() const;
    int wordCount() const;
    int charCount() const;
    int lineCount() const;
    QStringList recentFiles() const { return m_recentFiles; }
    QVariantList tabs() const;
    int currentTab() const { return m_current; }
    int tabCount() const { return int(m_tabs.size()); }
    int dirtyTabCount() const;

    Q_INVOKABLE void loadWelcome(const QString &language = QStringLiteral("ar"));
    Q_INVOKABLE void newDocument();
    Q_INVOKABLE void newTab();
    Q_INVOKABLE bool loadFile(const QUrl &url);
    Q_INVOKABLE bool loadFilePath(const QString &path);
    Q_INVOKABLE bool openFile(const QUrl &url);
    Q_INVOKABLE bool openFilePath(const QString &path);
    Q_INVOKABLE void selectTab(int index);
    Q_INVOKABLE bool closeTab(int index);
    Q_INVOKABLE void discardChanges();
    Q_INVOKABLE QUrl suggestedSaveUrl() const;
    Q_INVOKABLE QUrl suggestedExportUrl(const QString &extension) const;
    Q_INVOKABLE bool saveFile(const QUrl &url = QUrl());
    Q_INVOKABLE void updateText(const QString &text);
    Q_INVOKABLE void removeRecent(const QString &path);
    Q_INVOKABLE void clearRecent();

signals:
    void textChanged();
    void textLoaded(const QString &text);
    void fileInfoChanged();
    void dirtyChanged();
    void statsChanged();
    void recentFilesChanged();
    void tabsChanged();
    void currentTabChanged();
    void errorOccurred(const QString &message);
    void saved(const QString &path);

private:
    struct Tab {
        int id = 0;
        QString text;
        QString filePath;
        QString fileName = QStringLiteral("Untitled.md");
        bool dirty = false;
        bool autoRtl = false;
        int wordCount = 0;
        int charCount = 0;
        int lineCount = 1;
    };

    Tab &activeTab();
    const Tab &activeTab() const;
    Tab makeTab();
    void setLoadedContent(const QString &text, const QString &path, const QString &name, bool dirty);
    bool readFile(const QUrl &url, QString &content, QString &absolutePath, QString &name);
    bool isPristine(const Tab &tab) const;
    bool recomputeStats(Tab &tab) const;
    void emitActiveDocument();
    void addRecent(const QString &path);
    void persistRecent();

    QVector<Tab> m_tabs;
    int m_current = 0;
    int m_nextTabId = 1;
    QStringList m_recentFiles;
};
