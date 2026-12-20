#include "documentcontroller.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>

#include <memory>
#include <utility>

namespace {

constexpr int kMaxRecentFiles = 8;

std::unique_ptr<QSettings> makeSettings()
{
    const QString testSettings = qEnvironmentVariable("EDDORA_TEST_SETTINGS");
    if (!testSettings.isEmpty())
        return std::make_unique<QSettings>(testSettings, QSettings::IniFormat);
    return std::make_unique<QSettings>(QStringLiteral("Eddora"), QStringLiteral("Eddora"));
}

QString decodeDocument(const QByteArray &data)
{
    QString content = QString::fromUtf8(data);
    if (content.startsWith(QChar(0xFEFF)))
        content.remove(0, 1);
    // TextEdit normalises newlines to LF internally; normalise on load too so
    // simply opening a CRLF document never marks it dirty.
    content.replace(QLatin1String("\r\n"), QLatin1String("\n"));
    content.replace(QLatin1Char('\r'), QLatin1Char('\n'));
    return content;
}

QString localPathFromUrl(const QUrl &url)
{
    if (url.isEmpty())
        return QString();
    if (url.isLocalFile())
        return QDir::cleanPath(url.toLocalFile());
    const QString raw = url.toString();
    if (raw.startsWith(QLatin1String("file:"), Qt::CaseInsensitive))
        return QDir::cleanPath(QUrl(raw).toLocalFile());
    return QDir::cleanPath(raw);
}

QString canonicalPath(const QString &path)
{
    if (path.isEmpty())
        return QString();
    const QFileInfo info(path);
    const QString canonical = info.canonicalFilePath();
    if (!canonical.isEmpty())
        return canonical;
    return QDir::cleanPath(info.absoluteFilePath());
}

bool isRtlLetter(QChar ch)
{
    const ushort u = ch.unicode();
    return (u >= 0x0590 && u <= 0x08FF) || (u >= 0xFB1D && u <= 0xFDFF)
           || (u >= 0xFE70 && u <= 0xFEFF);
}

bool isLatinLetter(QChar ch)
{
    const ushort u = ch.unicode();
    return (u >= 0x0041 && u <= 0x005A) || (u >= 0x0061 && u <= 0x007A)
           || (u >= 0x00C0 && u <= 0x024F);
}

bool isWordChar(QChar ch)
{
    return ch.isLetterOrNumber() || ch.isMark();
}

} // namespace

DocumentController::DocumentController(QObject *parent)
    : QObject(parent)
{
    m_tabs.append(makeTab());
    auto settings = makeSettings();
    m_recentFiles = settings->value(QStringLiteral("recentFiles")).toStringList();
    m_recentFiles.removeAll(QString());
}

DocumentController::Tab DocumentController::makeTab()
{
    Tab tab;
    tab.id = m_nextTabId++;
    return tab;
}

DocumentController::Tab &DocumentController::activeTab()
{
    return m_tabs[m_current];
}

const DocumentController::Tab &DocumentController::activeTab() const
{
    return m_tabs.at(m_current);
}

QString DocumentController::text() const
{
    return activeTab().text;
}

QString DocumentController::filePath() const
{
    return activeTab().filePath;
}

QString DocumentController::fileName() const
{
    return activeTab().fileName;
}

bool DocumentController::dirty() const
{
    return activeTab().dirty;
}

bool DocumentController::autoRtl() const
{
    return activeTab().autoRtl;
}

int DocumentController::wordCount() const
{
    return activeTab().wordCount;
}

int DocumentController::charCount() const
{
    return activeTab().charCount;
}

int DocumentController::lineCount() const
{
    return activeTab().lineCount;
}

QVariantList DocumentController::tabs() const
{
    QVariantList list;
    list.reserve(m_tabs.size());
    for (int i = 0; i < m_tabs.size(); ++i) {
        const Tab &tab = m_tabs.at(i);
        QVariantMap entry;
        entry.insert(QStringLiteral("index"), i);
        entry.insert(QStringLiteral("id"), tab.id);
        entry.insert(QStringLiteral("fileName"), tab.fileName);
        entry.insert(QStringLiteral("filePath"), tab.filePath);
        entry.insert(QStringLiteral("dirty"), tab.dirty);
        entry.insert(QStringLiteral("active"), i == m_current);
        list.append(entry);
    }
    return list;
}

int DocumentController::dirtyTabCount() const
{
    int count = 0;
    for (const Tab &tab : m_tabs) {
        if (tab.dirty)
            ++count;
    }
    return count;
}

QUrl DocumentController::fileUrl() const
{
    const QString path = filePath();
    if (path.isEmpty())
        return QUrl();
    return QUrl::fromLocalFile(path);
}

QUrl DocumentController::folderUrl() const
{
    QString folder;
    const QString path = filePath();
    if (!path.isEmpty())
        folder = QFileInfo(path).absolutePath();
    else
        folder = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (folder.isEmpty())
        folder = QDir::homePath();
    if (!folder.endsWith(QLatin1Char('/')) && !folder.endsWith(QLatin1Char('\\')))
        folder += QLatin1Char('/');
    return QUrl::fromLocalFile(folder);
}

bool DocumentController::recomputeStats(Tab &tab) const
{
    int words = 0;
    bool inWord = false;
    int rtlLetters = 0;
    int latinLetters = 0;
    bool firstStrongKnown = false;
    bool firstStrongRtl = false;

    for (const QChar ch : std::as_const(tab.text)) {
        const bool wordChar = isWordChar(ch);
        if (wordChar && !inWord)
            ++words;
        inWord = wordChar;

        if (isRtlLetter(ch)) {
            ++rtlLetters;
            if (!firstStrongKnown) {
                firstStrongKnown = true;
                firstStrongRtl = true;
            }
        } else if (isLatinLetter(ch)) {
            ++latinLetters;
            if (!firstStrongKnown) {
                firstStrongKnown = true;
                firstStrongRtl = false;
            }
        }
    }

    const bool autoRtl = rtlLetters > latinLetters
                         || (rtlLetters == latinLetters && rtlLetters > 0 && firstStrongRtl);
    const int chars = tab.text.size();
    const int lines = tab.text.isEmpty() ? 1 : (tab.text.count(QLatin1Char('\n')) + 1);

    if (tab.wordCount == words && tab.charCount == chars && tab.lineCount == lines
        && tab.autoRtl == autoRtl) {
        return false;
    }
    tab.wordCount = words;
    tab.charCount = chars;
    tab.lineCount = lines;
    tab.autoRtl = autoRtl;
    return true;
}

void DocumentController::emitActiveDocument()
{
    emit textChanged();
    emit textLoaded(activeTab().text);
    emit fileInfoChanged();
    emit dirtyChanged();
    emit statsChanged();
    emit tabsChanged();
}

void DocumentController::setLoadedContent(const QString &text, const QString &path,
                                          const QString &name, bool dirty)
{
    Tab &tab = activeTab();
    tab.text = text;
    tab.filePath = path;
    tab.fileName = name.isEmpty() ? QStringLiteral("Untitled.md") : name;
    tab.dirty = dirty;
    const bool statsChangedNow = recomputeStats(tab);
    emit textChanged();
    emit textLoaded(tab.text);
    emit fileInfoChanged();
    emit dirtyChanged();
    if (statsChangedNow)
        emit statsChanged();
    emit tabsChanged();
}

void DocumentController::newDocument()
{
    setLoadedContent(QString(), QString(), QStringLiteral("Untitled.md"), false);
}

bool DocumentController::isPristine(const Tab &tab) const
{
    return tab.filePath.isEmpty() && tab.text.isEmpty() && !tab.dirty;
}

void DocumentController::newTab()
{
    m_tabs.append(makeTab());
    m_current = int(m_tabs.size()) - 1;
    emit currentTabChanged();
    emitActiveDocument();
}

void DocumentController::selectTab(int index)
{
    if (index < 0 || index >= m_tabs.size() || index == m_current)
        return;
    m_current = index;
    emit currentTabChanged();
    emit textChanged();
    emit textLoaded(activeTab().text);
    emit fileInfoChanged();
    emit dirtyChanged();
    emit statsChanged();
    emit tabsChanged();
}

bool DocumentController::closeTab(int index)
{
    if (index < 0 || index >= m_tabs.size())
        return false;
    const bool wasActive = index == m_current;
    const int previousCurrent = m_current;
    m_tabs.removeAt(index);
    if (m_tabs.isEmpty())
        m_tabs.append(makeTab());
    if (index < m_current)
        --m_current;
    else if (index == m_current && m_current >= m_tabs.size())
        m_current = int(m_tabs.size()) - 1;

    const bool currentChanged = m_current != previousCurrent;
    emit tabsChanged();
    if (currentChanged)
        emit currentTabChanged();
    if (wasActive)
        emitActiveDocument();
    return true;
}

void DocumentController::discardChanges()
{
    Tab &tab = activeTab();
    if (!tab.dirty)
        return;
    tab.dirty = false;
    emit dirtyChanged();
    emit tabsChanged();
}

void DocumentController::saveSession() const
{
    QJsonArray tabsArray;
    for (const Tab &tab : m_tabs) {
        QJsonObject entry;
        entry.insert(QStringLiteral("filePath"), tab.filePath);
        entry.insert(QStringLiteral("fileName"), tab.fileName);
        entry.insert(QStringLiteral("dirty"), tab.dirty);
        entry.insert(QStringLiteral("text"), tab.text);
        tabsArray.append(entry);
    }
    QJsonObject root;
    root.insert(QStringLiteral("version"), 1);
    root.insert(QStringLiteral("currentTab"), m_current);
    root.insert(QStringLiteral("tabs"), tabsArray);
    makeSettings()->setValue(QStringLiteral("sessionTabs"),
                             QString::fromUtf8(QJsonDocument(root).toJson(QJsonDocument::Compact)));
}

bool DocumentController::restoreSession()
{
    const QString raw = makeSettings()->value(QStringLiteral("sessionTabs")).toString();
    if (raw.trimmed().isEmpty())
        return false;
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(raw.toUtf8(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject())
        return false;
    const QJsonArray tabsArray = document.object().value(QStringLiteral("tabs")).toArray();
    if (tabsArray.isEmpty())
        return false;

    QVector<Tab> restoredTabs;
    restoredTabs.reserve(tabsArray.size());
    for (const QJsonValue &value : tabsArray) {
        if (!value.isObject())
            continue;
        const QJsonObject entry = value.toObject();
        Tab tab = makeTab();
        tab.filePath = entry.value(QStringLiteral("filePath")).toString();
        tab.fileName = entry.value(QStringLiteral("fileName")).toString();
        tab.dirty = entry.value(QStringLiteral("dirty")).toBool(false);
        tab.text = entry.value(QStringLiteral("text")).toString();
        if (tab.fileName.isEmpty())
            tab.fileName = QStringLiteral("Untitled.md");
        if (!tab.filePath.isEmpty()) {
            if (!tab.dirty) {
                QFile file(tab.filePath);
                if (file.open(QIODevice::ReadOnly)) {
                    tab.text = decodeDocument(file.readAll());
                    tab.fileName = QFileInfo(tab.filePath).fileName();
                    tab.dirty = false;
                } else {
                    // Keep the remembered content but flag it so the user
                    // notices the file is no longer available on disk.
                    tab.dirty = true;
                }
            }
        } else if (!tab.dirty) {
            // A clean untitled tab is always blank; discarded edits should not
            // reappear on the next launch.
            tab.text.clear();
            tab.fileName = QStringLiteral("Untitled.md");
        }
        recomputeStats(tab);
        restoredTabs.append(tab);
    }
    if (restoredTabs.isEmpty())
        return false;

    m_tabs = restoredTabs;
    m_current = qBound(0, document.object().value(QStringLiteral("currentTab")).toInt(0),
                       int(m_tabs.size()) - 1);
    return true;
}

bool DocumentController::readFile(const QUrl &url, QString &content, QString &absolutePath,
                                  QString &name)
{
    const QString path = localPathFromUrl(url);
    if (path.isEmpty()) {
        emit errorOccurred(tr("No file was selected."));
        return false;
    }
    QFileInfo info(path);
    if (!info.exists() || !info.isFile()) {
        emit errorOccurred(tr("The file could not be found: %1").arg(QDir::toNativeSeparators(path)));
        return false;
    }
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        emit errorOccurred(tr("Could not open %1: %2").arg(info.fileName(), file.errorString()));
        return false;
    }
    content = decodeDocument(file.readAll());
    absolutePath = info.absoluteFilePath();
    name = info.fileName();
    return true;
}

bool DocumentController::loadFile(const QUrl &url)
{
    QString content;
    QString absolute;
    QString name;
    if (!readFile(url, content, absolute, name))
        return false;
    setLoadedContent(content, absolute, name, false);
    addRecent(absolute);
    return true;
}

bool DocumentController::loadFilePath(const QString &path)
{
    return loadFile(QUrl::fromLocalFile(path));
}

bool DocumentController::openFile(const QUrl &url)
{
    const QString requestedPath = localPathFromUrl(url);
    if (requestedPath.isEmpty()) {
        emit errorOccurred(tr("No file was selected."));
        return false;
    }
    QFileInfo info(requestedPath);
    if (!info.exists() || !info.isFile()) {
        emit errorOccurred(tr("The file could not be found: %1")
                               .arg(QDir::toNativeSeparators(requestedPath)));
        return false;
    }

    const QString canonical = canonicalPath(info.absoluteFilePath());
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (!m_tabs.at(i).filePath.isEmpty()
            && canonicalPath(m_tabs.at(i).filePath) == canonical) {
            selectTab(i);
            return true;
        }
    }

    QString content;
    QString absolute;
    QString name;
    if (!readFile(url, content, absolute, name))
        return false;

    if (isPristine(activeTab())) {
        setLoadedContent(content, absolute, name, false);
    } else {
        m_tabs.append(makeTab());
        m_current = int(m_tabs.size()) - 1;
        emit currentTabChanged();
        setLoadedContent(content, absolute, name, false);
    }
    addRecent(absolute);
    return true;
}

bool DocumentController::openFilePath(const QString &path)
{
    return openFile(QUrl::fromLocalFile(path));
}

QUrl DocumentController::suggestedSaveUrl() const
{
    const Tab &tab = activeTab();
    if (!tab.filePath.isEmpty())
        return QUrl::fromLocalFile(tab.filePath);
    const QString folder = folderUrl().toLocalFile();
    return QUrl::fromLocalFile(folder + tab.fileName);
}

QUrl DocumentController::suggestedExportUrl(const QString &extension) const
{
    QString ext = extension.trimmed().toLower();
    while (ext.startsWith(QLatin1Char('.')))
        ext.remove(0, 1);
    if (ext.isEmpty())
        ext = QStringLiteral("html");
    QString base;
    const Tab &tab = activeTab();
    if (!tab.filePath.isEmpty()) {
        const QFileInfo info(tab.filePath);
        base = info.absolutePath() + QLatin1Char('/') + info.completeBaseName();
    } else {
        QString stem = QFileInfo(tab.fileName).completeBaseName();
        if (stem.isEmpty())
            stem = QStringLiteral("Untitled");
        base = folderUrl().toLocalFile() + stem;
    }
    return QUrl::fromLocalFile(base + QLatin1Char('.') + ext);
}

bool DocumentController::saveFile(const QUrl &url)
{
    Tab &tab = activeTab();
    QString path = localPathFromUrl(url);
    if (path.isEmpty())
        path = tab.filePath;
    if (path.isEmpty()) {
        emit errorOccurred(tr("Choose a file name before saving."));
        return false;
    }
    if (QFileInfo(path).suffix().isEmpty())
        path += QLatin1String(".md");

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        emit errorOccurred(tr("Could not save %1: %2").arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }
    const QByteArray data = tab.text.toUtf8();
    if (file.write(data) != data.size() || !file.commit()) {
        emit errorOccurred(tr("Could not save %1: %2").arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }

    const QString absolute = QFileInfo(path).absoluteFilePath();
    tab.filePath = absolute;
    tab.fileName = QFileInfo(absolute).fileName();
    const bool wasDirty = tab.dirty;
    tab.dirty = false;
    emit fileInfoChanged();
    if (wasDirty)
        emit dirtyChanged();
    emit tabsChanged();
    addRecent(absolute);
    emit saved(absolute);
    return true;
}

void DocumentController::updateText(const QString &text)
{
    Tab &tab = activeTab();
    if (tab.text == text)
        return;
    tab.text = text;
    if (!tab.dirty) {
        tab.dirty = true;
        emit dirtyChanged();
        emit tabsChanged();
    }
    if (recomputeStats(tab))
        emit statsChanged();
}

void DocumentController::addRecent(const QString &path)
{
    m_recentFiles.removeAll(path);
    m_recentFiles.prepend(path);
    while (m_recentFiles.size() > kMaxRecentFiles)
        m_recentFiles.removeLast();
    persistRecent();
    emit recentFilesChanged();
}

void DocumentController::removeRecent(const QString &path)
{
    if (m_recentFiles.removeAll(path) == 0)
        return;
    persistRecent();
    emit recentFilesChanged();
}

void DocumentController::clearRecent()
{
    if (m_recentFiles.isEmpty())
        return;
    m_recentFiles.clear();
    persistRecent();
    emit recentFilesChanged();
}

void DocumentController::persistRecent()
{
    makeSettings()->setValue(QStringLiteral("recentFiles"), m_recentFiles);
}
