#pragma once

#include <QObject>
#include <QStringList>
#include <QUrl>

// Owns the current Markdown document, file I/O, recent files and document stats.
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

public:
    explicit DocumentController(QObject *parent = nullptr);

    QString text() const { return m_text; }
    QString filePath() const { return m_filePath; }
    QString fileName() const { return m_fileName; }
    QUrl fileUrl() const;
    QUrl folderUrl() const;
    bool dirty() const { return m_dirty; }
    bool autoRtl() const { return m_autoRtl; }
    int wordCount() const { return m_wordCount; }
    int charCount() const { return m_charCount; }
    int lineCount() const { return m_lineCount; }
    QStringList recentFiles() const { return m_recentFiles; }

    Q_INVOKABLE void loadWelcome(const QString &language = QStringLiteral("ar"));
    Q_INVOKABLE void newDocument();
    Q_INVOKABLE bool loadFile(const QUrl &url);
    Q_INVOKABLE bool loadFilePath(const QString &path);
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
    void errorOccurred(const QString &message);
    void saved(const QString &path);

private:
    void setLoadedContent(const QString &text, const QString &path, const QString &name, bool dirty);
    void updateStats();
    void addRecent(const QString &path);
    void persistRecent();

    QString m_text;
    QString m_filePath;
    QString m_fileName = QStringLiteral("Untitled.md");
    bool m_dirty = false;
    bool m_autoRtl = false;
    int m_wordCount = 0;
    int m_charCount = 0;
    int m_lineCount = 1;
    QStringList m_recentFiles;
};
