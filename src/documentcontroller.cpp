#include "documentcontroller.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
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
    auto settings = makeSettings();
    m_recentFiles = settings->value(QStringLiteral("recentFiles")).toStringList();
    m_recentFiles.removeAll(QString());
}

QUrl DocumentController::fileUrl() const
{
    if (m_filePath.isEmpty())
        return QUrl();
    return QUrl::fromLocalFile(m_filePath);
}

QUrl DocumentController::folderUrl() const
{
    QString folder;
    if (!m_filePath.isEmpty())
        folder = QFileInfo(m_filePath).absolutePath();
    else
        folder = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (folder.isEmpty())
        folder = QDir::homePath();
    if (!folder.endsWith(QLatin1Char('/')) && !folder.endsWith(QLatin1Char('\\')))
        folder += QLatin1Char('/');
    return QUrl::fromLocalFile(folder);
}

void DocumentController::setLoadedContent(const QString &text, const QString &path,
                                          const QString &name, bool dirty)
{
    m_text = text;
    m_filePath = path;
    m_fileName = name.isEmpty() ? QStringLiteral("Untitled.md") : name;
    m_dirty = dirty;
    updateStats();
    emit textChanged();
    emit textLoaded(m_text);
    emit fileInfoChanged();
    emit dirtyChanged();
}

void DocumentController::loadWelcome(const QString &language)
{
    const bool english = language.compare(QLatin1String("en"), Qt::CaseInsensitive) == 0;
    const QString resource = english ? QStringLiteral(":/samples/welcome-en.md")
                                      : QStringLiteral(":/samples/welcome-ar.md");
    QFile file(resource);
    if (!file.open(QIODevice::ReadOnly)) {
        setLoadedContent(QString(), QString(), QStringLiteral("Untitled.md"), false);
        return;
    }
    const QString content = decodeDocument(file.readAll());
    setLoadedContent(content, QString(), english ? QStringLiteral("welcome-en.md") : QStringLiteral("welcome-ar.md"), false);
}

void DocumentController::newDocument()
{
    setLoadedContent(QString(), QString(), QStringLiteral("Untitled.md"), false);
}

bool DocumentController::loadFile(const QUrl &url)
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
    const QString content = decodeDocument(file.readAll());
    const QString absolute = info.absoluteFilePath();
    setLoadedContent(content, absolute, info.fileName(), false);
    addRecent(absolute);
    return true;
}

bool DocumentController::loadFilePath(const QString &path)
{
    return loadFile(QUrl::fromLocalFile(path));
}

QUrl DocumentController::suggestedSaveUrl() const
{
    if (!m_filePath.isEmpty())
        return QUrl::fromLocalFile(m_filePath);
    const QString folder = folderUrl().toLocalFile();
    return QUrl::fromLocalFile(folder + m_fileName);
}

QUrl DocumentController::suggestedExportUrl(const QString &extension) const
{
    QString ext = extension.trimmed().toLower();
    while (ext.startsWith(QLatin1Char('.')))
        ext.remove(0, 1);
    if (ext.isEmpty())
        ext = QStringLiteral("html");
    QString base;
    if (!m_filePath.isEmpty()) {
        const QFileInfo info(m_filePath);
        base = info.absolutePath() + QLatin1Char('/') + info.completeBaseName();
    } else {
        QString stem = QFileInfo(m_fileName).completeBaseName();
        if (stem.isEmpty())
            stem = QStringLiteral("Untitled");
        base = folderUrl().toLocalFile() + stem;
    }
    return QUrl::fromLocalFile(base + QLatin1Char('.') + ext);
}

bool DocumentController::saveFile(const QUrl &url)
{
    QString path = localPathFromUrl(url);
    if (path.isEmpty())
        path = m_filePath;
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
    const QByteArray data = m_text.toUtf8();
    if (file.write(data) != data.size() || !file.commit()) {
        emit errorOccurred(tr("Could not save %1: %2").arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }

    const QString absolute = QFileInfo(path).absoluteFilePath();
    m_filePath = absolute;
    m_fileName = QFileInfo(absolute).fileName();
    const bool wasDirty = m_dirty;
    m_dirty = false;
    emit fileInfoChanged();
    if (wasDirty)
        emit dirtyChanged();
    addRecent(absolute);
    emit saved(absolute);
    return true;
}

void DocumentController::updateText(const QString &text)
{
    if (m_text == text)
        return;
    m_text = text;
    if (!m_dirty) {
        m_dirty = true;
        emit dirtyChanged();
    }
    updateStats();
}

void DocumentController::updateStats()
{
    int words = 0;
    bool inWord = false;
    int rtlLetters = 0;
    int latinLetters = 0;
    bool firstStrongKnown = false;
    bool firstStrongRtl = false;

    for (const QChar ch : std::as_const(m_text)) {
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

    const bool autoRtl = rtlLetters > latinLetters || (rtlLetters == latinLetters && rtlLetters > 0 && firstStrongRtl);
    const int chars = m_text.size();
    const int lines = m_text.isEmpty() ? 1 : (m_text.count(QLatin1Char('\n')) + 1);

    if (m_wordCount == words && m_charCount == chars && m_lineCount == lines && m_autoRtl == autoRtl)
        return;
    m_wordCount = words;
    m_charCount = chars;
    m_lineCount = lines;
    m_autoRtl = autoRtl;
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
