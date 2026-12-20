#include "documentexporter.h"

#include "markdownparser.h"

#include <QBuffer>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QHash>
#include <QImage>
#include <QMarginsF>
#include <QMimeDatabase>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSvgRenderer>
#include <QTextDocument>
#include <QTimer>
#include <QUrl>
#include <QVariantList>
#include <QVector>

#include <algorithm>
#include <cmath>

namespace {

constexpr int kPdfImageMaxWidth = 620;
constexpr qint64 kMaxRemoteImageBytes = 25 * 1024 * 1024;
constexpr int kRemoteImageTimeoutMs = 12000;
constexpr int kMaxRemoteImageRedirects = 5;

QString escapeHtml(const QString &s)
{
    QString out;
    out.reserve(s.size() + 16);
    for (const QChar ch : s) {
        switch (ch.unicode()) {
        case '&': out += QLatin1String("&amp;"); break;
        case '<': out += QLatin1String("&lt;"); break;
        case '>': out += QLatin1String("&gt;"); break;
        case '"': out += QLatin1String("&quot;"); break;
        default: out += ch; break;
        }
    }
    return out;
}

QString escapeAttr(const QString &s)
{
    return escapeHtml(s);
}

QString htmlDecode(QString s)
{
    s.replace(QLatin1String("&lt;"), QLatin1String("<"));
    s.replace(QLatin1String("&gt;"), QLatin1String(">"));
    s.replace(QLatin1String("&quot;"), QLatin1String("\""));
    s.replace(QLatin1String("&amp;"), QLatin1String("&"));
    return s;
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

struct Palette
{
    QString text;
    QString secondary;
    QString accent;
    QString accentSoft;
    QString link;
    QString inlineCode;
    QString inlineCodeBg;
    QString codeText;
    QString monoFont;
    QString hlKeyword;
    QString hlString;
    QString hlNumber;
    QString hlComment;
    QString hlFunction;
    QString hlTag;
    QString hlProperty;
};

Palette defaultPalette()
{
    Palette p;
    p.text = QStringLiteral("#0B2239");
    p.secondary = QStringLiteral("#536273");
    p.accent = QStringLiteral("#A47B1F");
    p.accentSoft = QStringLiteral("#F3E8C8");
    p.link = QStringLiteral("#16466B");
    p.inlineCode = QStringLiteral("#0B2D4B");
    p.inlineCodeBg = QStringLiteral("#E4EBF1");
    p.codeText = QStringLiteral("#F3F0E7");
    p.monoFont = QStringLiteral("JetBrains Mono");
    p.hlKeyword = QStringLiteral("#E2C05A");
    p.hlString = QStringLiteral("#9BCFB9");
    p.hlNumber = QStringLiteral("#E9AE74");
    p.hlComment = QStringLiteral("#7F97AB");
    p.hlFunction = QStringLiteral("#86BEE9");
    p.hlTag = QStringLiteral("#E2C05A");
    p.hlProperty = QStringLiteral("#C9D8E6");
    return p;
}

Palette paletteFromOverrides(const QVariantMap &overrides)
{
    Palette p = defaultPalette();
    auto set = [&](const char *key, QString &field) {
        const QString name = QLatin1String(key);
        if (overrides.contains(name)) {
            const QString value = overrides.value(name).toString().trimmed();
            if (!value.isEmpty())
                field = value;
        }
    };
    set("text", p.text);
    set("secondary", p.secondary);
    set("accent", p.accent);
    set("accentSoft", p.accentSoft);
    set("link", p.link);
    set("inlineCode", p.inlineCode);
    set("inlineCodeBg", p.inlineCodeBg);
    set("codeText", p.codeText);
    set("monoFont", p.monoFont);
    set("hlKeyword", p.hlKeyword);
    set("hlString", p.hlString);
    set("hlNumber", p.hlNumber);
    set("hlComment", p.hlComment);
    set("hlFunction", p.hlFunction);
    set("hlTag", p.hlTag);
    set("hlProperty", p.hlProperty);
    return p;
}

QVariantMap parserPalette(const Palette &p)
{
    QVariantMap m;
    m.insert(QStringLiteral("text"), p.text);
    m.insert(QStringLiteral("secondary"), p.secondary);
    m.insert(QStringLiteral("accent"), p.accent);
    m.insert(QStringLiteral("accentSoft"), p.accentSoft);
    m.insert(QStringLiteral("link"), p.link);
    m.insert(QStringLiteral("inlineCode"), p.inlineCode);
    m.insert(QStringLiteral("inlineCodeBg"), p.inlineCodeBg);
    m.insert(QStringLiteral("codeText"), p.codeText);
    m.insert(QStringLiteral("monoFont"), p.monoFont);
    m.insert(QStringLiteral("hlKeyword"), p.hlKeyword);
    m.insert(QStringLiteral("hlString"), p.hlString);
    m.insert(QStringLiteral("hlNumber"), p.hlNumber);
    m.insert(QStringLiteral("hlComment"), p.hlComment);
    m.insert(QStringLiteral("hlFunction"), p.hlFunction);
    m.insert(QStringLiteral("hlTag"), p.hlTag);
    m.insert(QStringLiteral("hlProperty"), p.hlProperty);
    return m;
}

QString dirAttr(bool rtl)
{
    return rtl ? QStringLiteral(" dir=\"rtl\"") : QStringLiteral(" dir=\"ltr\"");
}

QString alignName(bool rtl)
{
    return rtl ? QStringLiteral("right") : QStringLiteral("left");
}

QString orderedValue(const QString &marker)
{
    QString digits;
    for (const QChar ch : marker) {
        if (!ch.isDigit())
            break;
        digits += ch;
    }
    return digits;
}

QString standaloneCss(const Palette &p)
{
    QString css = QStringLiteral(R"CSS(
:root { color-scheme: light; }
* { box-sizing: border-box; }
html { background: #ECE9DF; }
body {
  margin: 0;
  padding: 36px 18px 64px;
  background: #ECE9DF;
  color: @@TEXT@@;
  font-family: 'Vazirmatn', 'Segoe UI', Tahoma, sans-serif;
  font-size: 17px;
  line-height: 1.75;
  -webkit-font-smoothing: antialiased;
}
.document {
  max-width: 860px;
  margin: 0 auto;
  padding: 56px 64px 64px;
  background: #F7F6F1;
  border: 1px solid #DDD8CB;
  border-radius: 18px;
  box-shadow: 0 18px 44px rgba(11, 34, 57, 0.10);
}
@media (max-width: 700px) {
  body { padding: 16px 10px 40px; }
  .document { padding: 28px 20px 40px; border-radius: 14px; }
}
p { margin: 0 0 16px; }
p:last-child { margin-bottom: 0; }
h1, h2, h3, h4, h5, h6 {
  color: #0B2D4B;
  line-height: 1.28;
  margin: 1.35em 0 0.45em;
  font-weight: 700;
}
h1 { font-size: 2.0em; }
h2 { font-size: 1.55em; }
h3 { font-size: 1.3em; }
h4 { font-size: 1.12em; }
h5 { font-size: 1.0em; }
h6 { font-size: 0.92em; }
.display {
  font-family: 'Cormorant Garamond', Georgia, 'Times New Roman', serif;
  font-weight: 700;
  letter-spacing: 0.01em;
  line-height: 1.12;
}
h1.display { font-size: 2.75em; }
h2.display { font-size: 2.15em; }
h3.display { font-size: 1.7em; }
.prose { font-family: 'Vazirmatn', 'Segoe UI', Tahoma, sans-serif; }
.nordic-rule {
  display: flex;
  align-items: center;
  gap: 7px;
  margin: 4px 0 14px;
}
.nordic-rule::before,
.nordic-rule::after {
  content: "";
  width: 34px;
  height: 1px;
  background: #C6BEAD;
}
.nordic-rule span {
  width: 8px;
  height: 8px;
  background: #B18A24;
  transform: rotate(45deg);
  border-radius: 1px;
}
blockquote {
  margin: 18px 0;
  padding: 16px 20px;
  color: @@SECONDARY@@;
  background: #EFECE3;
  border: 1px solid #DDD6C6;
  border-inline-start: 3px solid #B18A24;
  border-radius: 10px;
}
blockquote p { margin-bottom: 10px; }
blockquote p:last-child { margin-bottom: 0; }
ul, ol { margin: 0 0 16px; padding-inline-start: 1.6em; }
li { margin: 4px 0; }
li::marker { color: #B18A24; font-weight: 600; }
li.task { list-style: none; margin-inline-start: -1.35em; }
.task-box {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  width: 17px;
  height: 17px;
  margin-inline-end: 8px;
  border: 1.5px solid #C6BEAD;
  border-radius: 5px;
  vertical-align: -2px;
  font-size: 12px;
  line-height: 1;
  color: #FFFDF9;
  background: transparent;
}
.task-box.checked { background: #B18A24; border-color: #B18A24; }
a {
  color: @@LINK@@;
  text-decoration: underline;
  text-underline-offset: 2px;
}
a:hover { color: #0E3552; }
code { font-family: 'JetBrains Mono', Consolas, monospace; }
.code-card {
  margin: 18px 0;
  overflow: hidden;
  direction: ltr;
  text-align: left;
  background: #071C2F;
  border: 1px solid #1B3A53;
  border-radius: 11px;
}
.code-header {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 8px 14px;
  background: #051625;
  border-bottom: 1px solid #1B3A53;
  color: #8FA7BA;
  font-family: 'JetBrains Mono', Consolas, monospace;
  font-size: 11px;
  font-weight: 600;
  letter-spacing: 0.08em;
}
.code-dots { display: inline-flex; gap: 5px; }
.code-dot {
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background: rgba(143, 167, 186, 0.45);
}
.code-dot.gold { background: #D4AF37; }
.code-body {
  padding: 14px 18px;
  overflow-x: auto;
  color: #F3F0E7;
  font-family: 'JetBrains Mono', Consolas, monospace;
  font-size: 0.86em;
  line-height: 1.55;
  text-align: left;
}
.table-wrap {
  margin: 18px 0;
  overflow-x: auto;
  background: #FFFDF9;
  border: 1px solid #DDD8CB;
  border-radius: 11px;
}
table { width: 100%; border-collapse: collapse; font-size: 0.94em; }
th {
  padding: 10px 14px;
  color: #0B2D4B;
  font-weight: 700;
  background: #ECE8DD;
  border-bottom: 1px solid #DDD8CB;
}
td { padding: 10px 14px; border-top: 1px solid #DDD8CB; vertical-align: top; }
tbody tr:nth-child(even) { background: #F3F1E8; }
hr { border: 0; border-top: 1px solid #DDD8CB; margin: 24px 0; }
figure.image-block { margin: 20px 0; text-align: center; }
figure.image-block img { max-width: 100%; height: auto; border-radius: 10px; }
.mermaid-card {
  margin: 18px 0;
  overflow: hidden;
  direction: ltr;
  background: #FFFDF9;
  border: 1px solid #DDD8CB;
  border-radius: 11px;
}
.mermaid-header {
  display: flex;
  align-items: center;
  gap: 9px;
  padding: 8px 14px;
  background: #ECE8DD;
  border-bottom: 1px solid #DDD8CB;
  color: #536273;
  font-family: 'JetBrains Mono', Consolas, monospace;
  font-size: 11px;
  font-weight: 600;
  letter-spacing: 0.08em;
}
.mermaid-dots { display: inline-flex; gap: 5px; }
.mermaid-body {
  padding: 20px 16px;
  text-align: center;
  background: #FFFDF9;
}
.mermaid-body svg { display: block; max-width: 100%; height: auto; margin: 0 auto; }
.mermaid-error {
  margin: 0 0 10px;
  color: #B4443F;
  font-family: 'JetBrains Mono', Consolas, monospace;
  font-size: 0.86em;
}
)CSS");
    css.replace(QLatin1String("@@TEXT@@"), p.text);
    css.replace(QLatin1String("@@SECONDARY@@"), p.secondary);
    css.replace(QLatin1String("@@LINK@@"), p.link);
    return css;
}

struct PdfImage
{
    QString url;
    QImage image;
};

struct PdfContext
{
    QVector<PdfImage> images;
};

class Renderer
{
public:
    Renderer(const Palette &palette, const QUrl &base)
        : p(palette), baseUrl(base)
    {
    }

    void setPdfImageMaxWidth(int maxWidth)
    {
        m_pdfImageMaxWidth = qMax(96, maxWidth);
    }

    // ----- Shared image helpers -------------------------------------------
    QUrl resolveImageUrl(const QString &rawUrl) const
    {
        const QString value = htmlDecode(rawUrl.trimmed());
        if (value.isEmpty() || value.startsWith(QLatin1String("data:"), Qt::CaseInsensitive))
            return QUrl();
        QUrl url(value);
        if (url.scheme().isEmpty()) {
            if (QDir::isAbsolutePath(value))
                url = QUrl::fromLocalFile(value);
            else if (baseUrl.isValid() && !baseUrl.isEmpty())
                url = baseUrl.resolved(QUrl(value));
        }
        return url;
    }

    QString imagePath(const QString &rawUrl) const
    {
        const QUrl url = resolveImageUrl(rawUrl);
        if (url.isEmpty())
            return QString();
        if (url.isLocalFile()) {
            const QString path = QDir::cleanPath(url.toLocalFile());
            if (QFileInfo::exists(path) && QFileInfo(path).isFile())
                return path;
            // Match the preview's tolerant image lookup for extensionless or
            // ambiguous references by probing common image suffixes.
            if (QFileInfo(path).suffix().isEmpty()) {
                static const QStringList extensions = {
                    QStringLiteral(".png"), QStringLiteral(".jpg"), QStringLiteral(".jpeg"),
                    QStringLiteral(".gif"), QStringLiteral(".webp"), QStringLiteral(".bmp"),
                    QStringLiteral(".svg"), QStringLiteral(".ico")
                };
                for (const QString &extension : extensions) {
                    const QString candidate = path + extension;
                    if (QFileInfo::exists(candidate) && QFileInfo(candidate).isFile())
                        return candidate;
                }
            }
            return path;
        }
        if (url.scheme() == QLatin1String("qrc"))
            return QStringLiteral(":") + url.path();
        return QString();
    }

    QByteArray fetchRemoteImage(const QUrl &startUrl) const
    {
        QUrl current = startUrl;
        for (int redirect = 0; redirect <= kMaxRemoteImageRedirects; ++redirect) {
            const QString scheme = current.scheme().toLower();
            if (scheme != QLatin1String("http") && scheme != QLatin1String("https"))
                return QByteArray();
            const QString cacheKey = current.toString();
            const auto cached = m_remoteImageCache.constFind(cacheKey);
            if (cached != m_remoteImageCache.constEnd())
                return cached.value();

            QNetworkRequest request(current);
            request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                                 QNetworkRequest::ManualRedirectPolicy);
            request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("Eddora/1.6"));
            request.setRawHeader("Accept", "image/*,*/*;q=0.8");

            QNetworkReply *reply = m_network.get(request);
            QEventLoop loop;
            QTimer timeout;
            timeout.setSingleShot(true);
            QObject::connect(&timeout, &QTimer::timeout, reply, &QNetworkReply::abort);
            QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
            QObject::connect(reply, &QNetworkReply::downloadProgress, reply,
                             [reply](qint64 received, qint64 total) {
                                 if (received > kMaxRemoteImageBytes
                                         || (total > 0 && total > kMaxRemoteImageBytes)) {
                                     reply->abort();
                                 }
                             });
            timeout.start(kRemoteImageTimeoutMs);
            loop.exec();
            timeout.stop();

            const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            const QUrl redirectUrl =
                reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
            const QNetworkReply::NetworkError error = reply->error();
            const QByteArray body = reply->readAll();
            reply->deleteLater();

            if (status >= 300 && status < 400 && redirectUrl.isValid()) {
                if (redirect == kMaxRemoteImageRedirects)
                    return QByteArray();
                current = current.resolved(redirectUrl);
                continue;
            }
            if (error != QNetworkReply::NoError || status < 200 || status >= 300
                    || body.isEmpty() || body.size() > kMaxRemoteImageBytes) {
                m_remoteImageCache.insert(cacheKey, QByteArray());
                return QByteArray();
            }
            m_remoteImageCache.insert(cacheKey, body);
            return body;
        }
        return QByteArray();
    }

    QByteArray imageBytes(const QString &rawUrl, QString *mimeName = nullptr) const
    {
        const QUrl url = resolveImageUrl(rawUrl);
        if (url.isEmpty())
            return QByteArray();
        QByteArray data;
        QString path;
        if (url.isLocalFile() || url.scheme() == QLatin1String("qrc")) {
            path = imagePath(rawUrl);
            if (path.isEmpty())
                return QByteArray();
            QFile file(path);
            if (!file.open(QIODevice::ReadOnly))
                return QByteArray();
            data = file.readAll();
        } else if (url.scheme() == QLatin1String("http")
                   || url.scheme() == QLatin1String("https")) {
            data = fetchRemoteImage(url);
        }
        if (data.isEmpty())
            return QByteArray();

        if (mimeName) {
            QMimeDatabase db;
            QMimeType type;
            if (!path.isEmpty())
                type = db.mimeTypeForFile(path, QMimeDatabase::MatchExtension);
            if (!type.isValid() || !type.name().startsWith(QLatin1String("image/")))
                type = db.mimeTypeForData(data);
            *mimeName = type.name().startsWith(QLatin1String("image/"))
                            ? type.name()
                            : QStringLiteral("image/png");
        }
        return data;
    }

    QString imageDataUri(const QString &rawUrl) const
    {
        QString mime;
        const QByteArray data = imageBytes(rawUrl, &mime);
        if (data.isEmpty())
            return QString();
        if (mime.isEmpty())
            mime = QStringLiteral("image/png");
        return QStringLiteral("data:%1;base64,%2")
            .arg(mime, QString::fromLatin1(data.toBase64()));
    }

    QImage loadImageData(const QByteArray &data) const
    {
        if (data.isEmpty())
            return QImage();
        QImage image;
        if (image.loadFromData(data))
            return image;
        QSvgRenderer renderer(data);
        if (!renderer.isValid())
            return QImage();
        QSize size = renderer.defaultSize();
        if (!size.isValid() || size.isEmpty())
            size = QSize(512, 512);
        QImage rendered(size, QImage::Format_ARGB32_Premultiplied);
        rendered.fill(Qt::transparent);
        QPainter painter(&rendered);
        renderer.render(&painter);
        painter.end();
        return rendered;
    }

    QString embedHtmlImages(const QString &html) const
    {
        static const QRegularExpression imgRe(QStringLiteral("<img\\b[^>]*>"),
                                              QRegularExpression::CaseInsensitiveOption);
        static const QRegularExpression srcRe(QStringLiteral("\\bsrc=\"([^\"]*)\""));
        QString out;
        int last = 0;
        QRegularExpressionMatchIterator it = imgRe.globalMatch(html);
        while (it.hasNext()) {
            const QRegularExpressionMatch match = it.next();
            out += html.mid(last, match.capturedStart() - last);
            QString tag = match.captured(0);
            const QRegularExpressionMatch src = srcRe.match(tag);
            if (src.hasMatch()) {
                const QString embedded = imageDataUri(src.captured(1));
                if (!embedded.isEmpty())
                    tag.replace(src.capturedStart(1), src.capturedLength(1), embedded);
            }
            out += tag;
            last = match.capturedEnd();
        }
        out += html.mid(last);
        return out;
    }

    QString registerPdfImage(const QString &rawUrl, PdfContext &ctx, int *outW, int *outH) const
    {
        const QByteArray data = imageBytes(rawUrl);
        if (data.isEmpty())
            return QString();
        const QImage image = loadImageData(data);
        if (image.isNull())
            return QString();
        int width = image.width();
        int height = image.height();
        if (width <= 0 || height <= 0)
            return QString();
        if (width > m_pdfImageMaxWidth) {
            height = std::max(1, qRound(double(height) * m_pdfImageMaxWidth / double(width)));
            width = m_pdfImageMaxWidth;
        }
        PdfImage resource;
        resource.url = QStringLiteral("eddora-image://%1").arg(ctx.images.size());
        resource.image = image;
        ctx.images.append(resource);
        if (outW)
            *outW = width;
        if (outH)
            *outH = height;
        return resource.url;
    }

    QString registerPdfSvg(const QString &svg, qreal naturalWidth, qreal naturalHeight,
                           PdfContext &ctx, int *outWidth, int *outHeight) const
    {
        if (svg.trimmed().isEmpty())
            return QString();
        QSvgRenderer renderer(svg.toUtf8());
        if (!renderer.isValid())
            return QString();
        QSizeF defaultSize = renderer.defaultSize();
        if (!defaultSize.isValid() || defaultSize.width() <= 0 || defaultSize.height() <= 0)
            defaultSize = QSizeF(naturalWidth, naturalHeight);
        const qreal natWidth = naturalWidth > 0 ? naturalWidth : std::max<qreal>(1.0, defaultSize.width());
        const qreal natHeight = naturalHeight > 0 ? naturalHeight : std::max<qreal>(1.0, defaultSize.height());
        const qreal logicalWidth = std::min<qreal>(natWidth, m_pdfImageMaxWidth);
        const int width = qMax(1, qRound(logicalWidth));
        const int height = qMax(1, qRound(logicalWidth * natHeight / natWidth));
        const int renderWidth = qMin(2400, width * 2);
        const qreal scale = qreal(renderWidth) / qreal(width);
        const int renderHeight = qMax(1, qRound(height * scale));

        QImage image(renderWidth, renderHeight, QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setRenderHint(QPainter::TextAntialiasing, true);
        renderer.render(&painter, QRectF(0, 0, renderWidth, renderHeight));
        painter.end();

        PdfImage resource;
        resource.url = QStringLiteral("eddora-svg://%1").arg(ctx.images.size());
        resource.image = image;
        ctx.images.append(resource);
        if (outWidth)
            *outWidth = width;
        if (outHeight)
            *outHeight = height;
        return resource.url;
    }

    QString preparePdfInline(const QString &html, PdfContext &ctx) const
    {
        static const QRegularExpression imgRe(QStringLiteral("<img\\b[^>]*>"),
                                              QRegularExpression::CaseInsensitiveOption);
        static const QRegularExpression srcRe(QStringLiteral("\\bsrc=\"([^\"]*)\""));
        QString out;
        int last = 0;
        QRegularExpressionMatchIterator it = imgRe.globalMatch(html);
        while (it.hasNext()) {
            const QRegularExpressionMatch match = it.next();
            out += html.mid(last, match.capturedStart() - last);
            QString tag = match.captured(0);
            const QRegularExpressionMatch src = srcRe.match(tag);
            if (src.hasMatch()) {
                int width = 0;
                int height = 0;
                const QString resource = registerPdfImage(src.captured(1), ctx, &width, &height);
                if (!resource.isEmpty()) {
                    tag = QStringLiteral("<img src=\"%1\" width=\"%2\" height=\"%3\" />")
                              .arg(resource)
                              .arg(width)
                              .arg(height);
                }
            }
            out += tag;
            last = match.capturedEnd();
        }
        out += html.mid(last);
        out.replace(QStringLiteral("<a href=\""),
                    QStringLiteral("<a style=\"color:%1; text-decoration:underline;\" href=\"").arg(p.link));
        return out;
    }

    // ----- Standalone HTML ------------------------------------------------
    QString htmlDocument(const QVariantList &blocks, const QString &title) const
    {
        const QString titleText = title.trimmed().isEmpty() ? QStringLiteral("Eddora document")
                                                            : title.trimmed();
        QString html;
        html.reserve(4096);
        html += QStringLiteral("<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n"
                               "<meta charset=\"utf-8\">\n"
                               "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
                               "<title>");
        html += escapeHtml(titleText);
        html += QStringLiteral("</title>\n<style>\n");
        html += standaloneCss(p);
        html += QStringLiteral("\n</style>\n</head>\n<body>\n<main class=\"document\">\n");
        html += renderHtmlBlocks(blocks, 0);
        html += QStringLiteral("\n</main>\n</body>\n</html>\n");
        return html;
    }

    QString renderHtmlBlocks(const QVariantList &blocks, int depth) const
    {
        if (depth > 16)
            return QString();
        QString out;
        for (const QVariant &entry : blocks)
            out += renderHtmlBlock(entry.toMap(), depth);
        return out;
    }

    QString renderHtmlBlock(const QVariantMap &block, int depth) const
    {
        const QString type = block.value(QStringLiteral("type")).toString();
        const bool rtl = block.value(QStringLiteral("rtl")).toBool();
        const QString align = alignName(rtl);

        if (type == QLatin1String("heading")) {
            const int level = qBound(1, block.value(QStringLiteral("level")).toInt(), 6);
            const bool display = !rtl && level <= 3;
            QString html = QStringLiteral("<h%1 class=\"%2\"%3 style=\"text-align:%4;\">%5</h%1>")
                               .arg(QString::number(level),
                                    display ? QStringLiteral("display") : QStringLiteral("prose"),
                                    dirAttr(rtl), align,
                                    embedHtmlImages(block.value(QStringLiteral("html")).toString()));
            if (level == 1) {
                html += QStringLiteral("<div class=\"nordic-rule\"%1 aria-hidden=\"true\"><span></span></div>")
                            .arg(dirAttr(rtl));
            }
            return html;
        }
        if (type == QLatin1String("paragraph")) {
            return QStringLiteral("<p%1 style=\"text-align:%2;\">%3</p>")
                .arg(dirAttr(rtl), align,
                     embedHtmlImages(block.value(QStringLiteral("html")).toString()));
        }
        if (type == QLatin1String("quote")) {
            return QStringLiteral("<blockquote%1 style=\"text-align:%2;\">%3</blockquote>")
                .arg(dirAttr(rtl), align,
                     renderHtmlBlocks(block.value(QStringLiteral("blocks")).toList(), depth + 1));
        }
        if (type == QLatin1String("list")) {
            const QVariantList items = block.value(QStringLiteral("items")).toList();
            if (items.isEmpty())
                return QString();
            int index = 0;
            const int level = items.first().toMap().value(QStringLiteral("level")).toInt();
            return QStringLiteral("<div class=\"list-block\"%1>%2</div>")
                .arg(dirAttr(rtl), renderHtmlList(items, index, level));
        }
        if (type == QLatin1String("mermaid")) {
            const QString svg = block.value(QStringLiteral("svg")).toString();
            if (!svg.isEmpty()) {
                return QStringLiteral(
                    "<figure class=\"mermaid-card\"><div class=\"mermaid-header\" dir=\"ltr\">"
                    "<span class=\"mermaid-dots\" aria-hidden=\"true\">"
                    "<span class=\"code-dot gold\"></span>"
                    "<span class=\"code-dot\"></span>"
                    "<span class=\"code-dot\"></span>"
                    "</span><span>MERMAID</span></div>"
                    "<div class=\"mermaid-body\">%1</div></figure>").arg(svg);
            }
            QVariantMap fallback = block;
            fallback.insert(QStringLiteral("type"), QStringLiteral("code"));
            fallback.insert(QStringLiteral("lang"), QStringLiteral("mermaid"));
            QString html = renderHtmlBlock(fallback, depth);
            const QString error = block.value(QStringLiteral("error")).toString();
            if (!error.isEmpty()) {
                html.prepend(QStringLiteral("<p class=\"mermaid-error\" dir=\"ltr\">%1</p>")
                                 .arg(escapeHtml(error)));
            }
            return html;
        }
        if (type == QLatin1String("code")) {
            const QString language = block.value(QStringLiteral("lang")).toString();
            const QString label = language.isEmpty() ? QStringLiteral("CODE") : language.toUpper();
            QString html = QStringLiteral(
                "<div class=\"code-card\" dir=\"ltr\">"
                "<div class=\"code-header\">"
                "<span class=\"code-dots\" aria-hidden=\"true\">"
                "<span class=\"code-dot gold\"></span>"
                "<span class=\"code-dot\"></span>"
                "<span class=\"code-dot\"></span>"
                "</span>"
                "<span class=\"code-lang\">%1</span>"
                "</div>"
                "<div class=\"code-body\">%2</div>"
                "</div>").arg(escapeHtml(label), block.value(QStringLiteral("html")).toString());
            return html;
        }
        if (type == QLatin1String("table")) {
            const QVariantList headers = block.value(QStringLiteral("headers")).toList();
            const QVariantList rows = block.value(QStringLiteral("rows")).toList();
            const QVariantList aligns = block.value(QStringLiteral("aligns")).toList();
            auto columnAlign = [&](int col) {
                const QString a = col < aligns.size() ? aligns.at(col).toString()
                                                      : QStringLiteral("start");
                if (a == QLatin1String("center"))
                    return QStringLiteral("center");
                if (a == QLatin1String("right"))
                    return QStringLiteral("right");
                if (a == QLatin1String("left"))
                    return QStringLiteral("left");
                return align;
            };
            QString html = QStringLiteral("<div class=\"table-wrap\"%1><table><thead><tr>").arg(dirAttr(rtl));
            for (int c = 0; c < headers.size(); ++c) {
                html += QStringLiteral("<th style=\"text-align:%1;\">%2</th>")
                            .arg(columnAlign(c),
                                 embedHtmlImages(headers.at(c).toString()));
            }
            html += QStringLiteral("</tr></thead><tbody>");
            for (const QVariant &rowEntry : rows) {
                const QVariantList cells = rowEntry.toMap().value(QStringLiteral("cells")).toList();
                html += QStringLiteral("<tr>");
                for (int c = 0; c < cells.size(); ++c) {
                    html += QStringLiteral("<td style=\"text-align:%1;\">%2</td>")
                                .arg(columnAlign(c), embedHtmlImages(cells.at(c).toString()));
                }
                html += QStringLiteral("</tr>");
            }
            html += QStringLiteral("</tbody></table></div>");
            return html;
        }
        if (type == QLatin1String("hr"))
            return QStringLiteral("<hr />");
        if (type == QLatin1String("image")) {
            const QString raw = block.value(QStringLiteral("url")).toString();
            QString src = imageDataUri(raw);
            if (src.isEmpty())
                src = escapeAttr(raw);
            const QString alt = escapeAttr(block.value(QStringLiteral("alt")).toString());
            const QString title = block.value(QStringLiteral("title")).toString();
            QString html = QStringLiteral("<figure class=\"image-block\" dir=\"ltr\"><img src=\"%1\" alt=\"%2\"")
                               .arg(src, alt);
            if (!title.isEmpty())
                html += QStringLiteral(" title=\"%1\"").arg(escapeAttr(title));
            html += QStringLiteral(" /></figure>");
            return html;
        }
        return escapeHtml(block.value(QStringLiteral("html")).toString());
    }

    QString renderHtmlList(const QVariantList &items, int &index, int level) const
    {
        QString out;
        while (index < items.size()) {
            const QVariantMap first = items.at(index).toMap();
            if (first.value(QStringLiteral("level")).toInt() != level)
                break;
            const bool ordered = first.value(QStringLiteral("ordered")).toBool();
            out += QStringLiteral("<%1%2>")
                       .arg(ordered ? QStringLiteral("ol") : QStringLiteral("ul"),
                            dirAttr(first.value(QStringLiteral("rtl")).toBool()));
            while (index < items.size()) {
                const QVariantMap item = items.at(index).toMap();
                if (item.value(QStringLiteral("level")).toInt() != level)
                    break;
                if (item.value(QStringLiteral("ordered")).toBool() != ordered)
                    break;
                const bool rtl = item.value(QStringLiteral("rtl")).toBool();
                const bool task = item.value(QStringLiteral("task")).toBool();
                const bool checked = item.value(QStringLiteral("checked")).toBool();
                QString attrs = QStringLiteral(" class=\"%1\"%2 style=\"text-align:%3;\"")
                                    .arg(task ? QStringLiteral("task")
                                              : (ordered ? QStringLiteral("ordered")
                                                         : QStringLiteral("bullet")),
                                         dirAttr(rtl), alignName(rtl));
                if (ordered && !task) {
                    const QString value = orderedValue(item.value(QStringLiteral("marker")).toString());
                    if (!value.isEmpty())
                        attrs += QStringLiteral(" value=\"%1\"").arg(value);
                }
                out += QStringLiteral("<li%1>").arg(attrs);
                if (task) {
                    out += checked
                               ? QStringLiteral("<span class=\"task-box checked\" aria-hidden=\"true\">&#10003;</span>")
                               : QStringLiteral("<span class=\"task-box\" aria-hidden=\"true\"></span>");
                }
                out += embedHtmlImages(item.value(QStringLiteral("html")).toString());
                ++index;
                while (index < items.size()
                       && items.at(index).toMap().value(QStringLiteral("level")).toInt() > level) {
                    const int childLevel = items.at(index).toMap().value(QStringLiteral("level")).toInt();
                    out += renderHtmlList(items, index, childLevel);
                }
                out += QStringLiteral("</li>");
            }
            out += QStringLiteral("</%1>").arg(ordered ? QStringLiteral("ol") : QStringLiteral("ul"));
        }
        return out;
    }

    // ----- PDF ------------------------------------------------------------
    QString pdfParagraph(const QString &html, bool rtl, const QString &color) const
    {
        return QStringLiteral("<p%1 align=\"%2\" style=\"margin-top:0px; margin-bottom:8px; color:%3;\">%4</p>")
            .arg(dirAttr(rtl), alignName(rtl), color, html);
    }

    QString pdfAlign(const QVariantList &aligns, int col, bool blockRtl) const
    {
        const QString a = col < aligns.size() ? aligns.at(col).toString()
                                              : QStringLiteral("start");
        if (a == QLatin1String("center"))
            return QStringLiteral("center");
        if (a == QLatin1String("right"))
            return QStringLiteral("right");
        if (a == QLatin1String("left"))
            return QStringLiteral("left");
        return blockRtl ? QStringLiteral("right") : QStringLiteral("left");
    }

    QString renderPdfDocument(const QVariantList &blocks, PdfContext &ctx) const
    {
        QString html;
        html.reserve(4096);
        html += QStringLiteral("<html><head><meta charset=\"utf-8\"></head>"
                               "<body style=\"color:%1; font-family:'Vazirmatn';\">").arg(p.text);
        html += renderPdfBlocks(blocks, ctx, 0);
        html += QStringLiteral("</body></html>");
        return html;
    }

    QString renderPdfBlocks(const QVariantList &blocks, PdfContext &ctx, int depth) const
    {
        if (depth > 16)
            return QString();
        QString out;
        for (const QVariant &entry : blocks)
            out += renderPdfBlock(entry.toMap(), ctx, depth);
        return out;
    }

    QString renderPdfBlock(const QVariantMap &block, PdfContext &ctx, int depth) const
    {
        const QString type = block.value(QStringLiteral("type")).toString();
        const bool rtl = block.value(QStringLiteral("rtl")).toBool();

        if (type == QLatin1String("heading")) {
            const int level = qBound(1, block.value(QStringLiteral("level")).toInt(), 6);
            const bool display = !rtl && level <= 3;
            double points = 11.0;
            if (level == 1)
                points = display ? 22.0 : 18.0;
            else if (level == 2)
                points = display ? 17.0 : 15.0;
            else if (level == 3)
                points = display ? 13.5 : 12.5;
            else if (level == 4)
                points = 11.5;
            const QString family = display ? QStringLiteral("Cormorant Garamond")
                                           : QStringLiteral("Vazirmatn");
            return QStringLiteral("<p%1 align=\"%2\" style=\"margin-top:12px; margin-bottom:5px; "
                                  "color:#0B2D4B; font-family:'%3'; font-size:%4pt; font-weight:bold;\">%5</p>")
                .arg(dirAttr(rtl), alignName(rtl), family,
                     QString::number(points, 'f', 1),
                     preparePdfInline(block.value(QStringLiteral("html")).toString(), ctx));
        }
        if (type == QLatin1String("paragraph")) {
            return pdfParagraph(preparePdfInline(block.value(QStringLiteral("html")).toString(), ctx),
                                rtl, p.text);
        }
        if (type == QLatin1String("quote")) {
            const QString inner = renderPdfBlocks(block.value(QStringLiteral("blocks")).toList(),
                                                  ctx, depth + 1);
            const QString cell = QStringLiteral("<td%1 bgcolor=\"#EFECE3\" style=\"padding:10px;\">%2</td>")
                                     .arg(dirAttr(rtl), inner);
            const QString bar = QStringLiteral("<td width=\"3\" bgcolor=\"#B18A24\"></td>");
            return QStringLiteral("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"0\" style=\"page-break-inside:avoid;\"><tr>%1</tr></table>"
                                  "<p style=\"margin-top:0px; margin-bottom:6px;\"></p>")
                .arg(rtl ? cell + bar : bar + cell);
        }
        if (type == QLatin1String("list")) {
            QString out;
            const QVariantList items = block.value(QStringLiteral("items")).toList();
            for (const QVariant &entry : items) {
                const QVariantMap item = entry.toMap();
                const int level = std::max(0, item.value(QStringLiteral("level")).toInt());
                const bool itemRtl = item.value(QStringLiteral("rtl")).toBool();
                const bool ordered = item.value(QStringLiteral("ordered")).toBool();
                const bool task = item.value(QStringLiteral("task")).toBool();
                const bool checked = item.value(QStringLiteral("checked")).toBool();
                QString marker;
                if (task)
                    marker = checked ? QStringLiteral("&#9745;") : QStringLiteral("&#9744;");
                else if (ordered)
                    marker = escapeHtml(item.value(QStringLiteral("marker")).toString());
                else
                    marker = QStringLiteral("&#8226;");
                const int indent = 4 + level * 18;
                const QString margin = itemRtl
                    ? QStringLiteral("margin-right:%1px; margin-left:0px;").arg(indent)
                    : QStringLiteral("margin-left:%1px; margin-right:0px;").arg(indent);
                out += QStringLiteral("<p%1 align=\"%2\" style=\"%3 margin-top:0px; margin-bottom:3px; color:%4;\">"
                                      "<span style=\"color:#B18A24;\">%5</span>&nbsp;&nbsp;%6</p>")
                           .arg(dirAttr(itemRtl), alignName(itemRtl), margin, p.text, marker,
                                preparePdfInline(item.value(QStringLiteral("html")).toString(), ctx));
            }
            return out;
        }
        if (type == QLatin1String("mermaid")) {
            const QString svg = block.value(QStringLiteral("svg")).toString();
            if (!svg.isEmpty()) {
                int width = 0;
                int height = 0;
                const QString resource = registerPdfSvg(svg,
                                                        block.value(QStringLiteral("svgWidth")).toReal(),
                                                        block.value(QStringLiteral("svgHeight")).toReal(),
                                                        ctx, &width, &height);
                if (!resource.isEmpty()) {
                    return QStringLiteral("<p dir=\"ltr\" align=\"center\">"
                                          "<img src=\"%1\" width=\"%2\" height=\"%3\" /></p>")
                        .arg(resource)
                        .arg(width)
                        .arg(height);
                }
            }
            const QString error = block.value(QStringLiteral("error")).toString();
            QVariantMap fallback = block;
            fallback.insert(QStringLiteral("type"), QStringLiteral("code"));
            fallback.insert(QStringLiteral("lang"), QStringLiteral("mermaid"));
            QString html = renderPdfBlock(fallback, ctx, depth);
            if (!error.isEmpty()) {
                html.prepend(QStringLiteral("<p dir=\"ltr\" align=\"left\" style=\"margin-top:0px; "
                                            "margin-bottom:6px; color:#B4443F; font-size:9pt;\">%1</p>")
                                 .arg(escapeHtml(error)));
            }
            return html;
        }
        if (type == QLatin1String("code")) {
            const QString language = block.value(QStringLiteral("lang")).toString();
            const QString label = language.isEmpty() ? QStringLiteral("CODE") : language.toUpper();
            // Use one table row per code line rather than one giant cell. Qt's
            // PDF printer lets a split cell's background bleed through the page
            // margins; small rows break cleanly between lines within the content
            // bounds while keeping the dark card seamless.
            const QStringList lines = block.value(QStringLiteral("html")).toString()
                                          .split(QStringLiteral("<br/>"));
            QString out = QStringLiteral(
                "<table width=\"100%\" cellspacing=\"0\" cellpadding=\"0\">"
                "<tr><td bgcolor=\"#051625\">"
                "<p dir=\"ltr\" align=\"left\" style=\"margin-top:0px; margin-bottom:0px; "
                "color:#8FA7BA; font-family:'JetBrains Mono'; font-size:8pt; font-weight:bold;\">"
                "&nbsp;&nbsp;%1</p></td></tr>").arg(escapeHtml(label));
            for (const QString &line : lines) {
                out += QStringLiteral(
                    "<tr><td bgcolor=\"#071C2F\">"
                    "<p dir=\"ltr\" align=\"left\" style=\"margin-top:0px; margin-bottom:0px; "
                    "color:#F3F0E7; font-family:'JetBrains Mono'; font-size:9pt;\">"
                    "&nbsp;&nbsp;%1</p></td></tr>").arg(line);
            }
            out += QStringLiteral(
                "<tr><td bgcolor=\"#071C2F\">"
                "<p dir=\"ltr\" align=\"left\" style=\"margin-top:0px; margin-bottom:0px; "
                "color:#071C2F; font-family:'JetBrains Mono'; font-size:3pt;\">&nbsp;</p>"
                "</td></tr></table>"
                "<p dir=\"ltr\" align=\"left\" style=\"margin-top:0px; margin-bottom:0px; "
                "font-size:4pt;\">&nbsp;</p>");
            return out;
        }
        if (type == QLatin1String("table")) {
            const QVariantList headers = block.value(QStringLiteral("headers")).toList();
            const QVariantList rows = block.value(QStringLiteral("rows")).toList();
            const QVariantList aligns = block.value(QStringLiteral("aligns")).toList();
            QString html = QStringLiteral("<table width=\"100%\" border=\"1\" cellspacing=\"0\" cellpadding=\"6\"%1>"
                                          "<tr bgcolor=\"#ECE8DD\">")
                               .arg(dirAttr(rtl));
            for (int c = 0; c < headers.size(); ++c) {
                html += QStringLiteral("<th align=\"%1\" style=\"color:#0B2D4B; font-weight:bold;\">%2</th>")
                            .arg(pdfAlign(aligns, c, rtl),
                                 preparePdfInline(headers.at(c).toString(), ctx));
            }
            html += QStringLiteral("</tr>");
            int rowIndex = 0;
            for (const QVariant &rowEntry : rows) {
                const QVariantList cells = rowEntry.toMap().value(QStringLiteral("cells")).toList();
                html += QStringLiteral("<tr bgcolor=\"%1\">")
                            .arg(rowIndex % 2 == 0 ? QStringLiteral("#FFFDF9") : QStringLiteral("#F3F1E8"));
                for (int c = 0; c < cells.size(); ++c) {
                    html += QStringLiteral("<td align=\"%1\" style=\"color:%2;\">%3</td>")
                                .arg(pdfAlign(aligns, c, rtl), p.text,
                                     preparePdfInline(cells.at(c).toString(), ctx));
                }
                html += QStringLiteral("</tr>");
                ++rowIndex;
            }
            html += QStringLiteral("</table><p style=\"margin-top:0px; margin-bottom:6px;\"></p>");
            return html;
        }
        if (type == QLatin1String("hr")) {
            return QStringLiteral("<hr style=\"color:#DDD8CB; background-color:#DDD8CB;\" />");
        }
        if (type == QLatin1String("image")) {
            const QString raw = block.value(QStringLiteral("url")).toString();
            int width = 0;
            int height = 0;
            const QString resource = registerPdfImage(raw, ctx, &width, &height);
            const QString alt = escapeHtml(block.value(QStringLiteral("alt")).toString());
            if (resource.isEmpty()) {
                return QStringLiteral("<p dir=\"ltr\" align=\"center\" style=\"color:%1;\">%2</p>")
                    .arg(p.secondary, alt);
            }
            return QStringLiteral("<p dir=\"ltr\" align=\"center\"><img src=\"%1\" width=\"%2\" height=\"%3\" /></p>")
                .arg(resource)
                .arg(width)
                .arg(height);
        }
        return pdfParagraph(escapeHtml(block.value(QStringLiteral("html")).toString()), rtl, p.text);
    }

private:
    Palette p;
    QUrl baseUrl;
    int m_pdfImageMaxWidth = kPdfImageMaxWidth;
    mutable QNetworkAccessManager m_network;
    mutable QHash<QString, QByteArray> m_remoteImageCache;
};

} // namespace

DocumentExporter::DocumentExporter(QObject *parent)
    : QObject(parent)
{
}

QString DocumentExporter::htmlDocument(const QString &markdown,
                                       const QUrl &baseUrl,
                                       const QVariantMap &palette,
                                       const QString &title) const
{
    const Palette p = paletteFromOverrides(palette);
    MarkdownParser parser;
    QVariantMap options;
    if (baseUrl.isValid() && !baseUrl.isEmpty())
        options.insert(QStringLiteral("baseUrl"), baseUrl);
    const QVariantList blocks = parser.parse(markdown, parserPalette(p), options);
    const Renderer renderer(p, baseUrl);
    return renderer.htmlDocument(blocks, title);
}

bool DocumentExporter::exportHtml(const QString &markdown,
                                  const QUrl &baseUrl,
                                  const QUrl &targetUrl,
                                  const QVariantMap &palette)
{
    QString path = localPathFromUrl(targetUrl);
    if (path.isEmpty()) {
        emit errorOccurred(tr("Choose a file name for the HTML export."));
        return false;
    }
    if (QFileInfo(path).suffix().isEmpty())
        path += QLatin1String(".html");
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        emit errorOccurred(tr("Could not export %1: %2")
                               .arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }
    const QString title = QFileInfo(path).completeBaseName();
    const QByteArray data = htmlDocument(markdown, baseUrl, palette, title).toUtf8();
    if (file.write(data) != data.size() || !file.commit()) {
        emit errorOccurred(tr("Could not export %1: %2")
                               .arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }
    return true;
}

bool DocumentExporter::exportPdf(const QString &markdown,
                                 const QUrl &baseUrl,
                                 const QUrl &targetUrl,
                                 const QVariantMap &palette)
{
    QString path = localPathFromUrl(targetUrl);
    if (path.isEmpty()) {
        emit errorOccurred(tr("Choose a file name for the PDF export."));
        return false;
    }
    if (QFileInfo(path).suffix().isEmpty())
        path += QLatin1String(".pdf");
    const QByteArray data = pdfBytes(markdown, baseUrl, palette,
                                     QFileInfo(path).completeBaseName());
    if (data.isEmpty()) {
        emit errorOccurred(tr("Could not render the PDF export."));
        return false;
    }
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        emit errorOccurred(tr("Could not export %1: %2")
                               .arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }
    if (file.write(data) != data.size() || !file.commit()) {
        emit errorOccurred(tr("Could not export %1: %2")
                               .arg(QFileInfo(path).fileName(), file.errorString()));
        return false;
    }
    return true;
}

QByteArray DocumentExporter::pdfBytes(const QString &markdown,
                                      const QUrl &baseUrl,
                                      const QVariantMap &palette,
                                      const QString &title) const
{
    const Palette p = paletteFromOverrides(palette);
    MarkdownParser parser;
    QVariantMap options;
    if (baseUrl.isValid() && !baseUrl.isEmpty())
        options.insert(QStringLiteral("baseUrl"), baseUrl);
    const QVariantList blocks = parser.parse(markdown, parserPalette(p), options);

    QByteArray output;
    {
        QBuffer buffer(&output);
        buffer.open(QIODevice::WriteOnly);
        QPdfWriter writer(&buffer);
        writer.setPageSize(QPageSize(QPageSize::A4));
        writer.setPageMargins(QMarginsF(18, 18, 18, 18), QPageLayout::Millimeter);
        writer.setResolution(300);
        writer.setTitle(title.isEmpty() ? QStringLiteral("Eddora document") : title);
        writer.setCreator(QStringLiteral("Eddora"));

        // QTextDocument::print() applies its own 2 cm inset inside the
        // printer's paint rect, so bound PDF images to that actual content
        // width (in document pixels at 96 dpi) rather than the page width.
        const QRectF paintRectPt = writer.pageLayout().paintRect(QPageLayout::Point);
        constexpr qreal kPrintInsetPt = 2.0 / 2.54 * 72.0;
        const qreal contentWidthPt = std::max<qreal>(72.0, paintRectPt.width() - 2.0 * kPrintInsetPt);
        const int maxImageWidthPx = std::max(96, int(std::floor(contentWidthPt * 96.0 / 72.0)) - 4);

        Renderer renderer(p, baseUrl);
        renderer.setPdfImageMaxWidth(maxImageWidthPx);
        PdfContext context;
        const QString html = renderer.renderPdfDocument(blocks, context);

        QTextDocument document;
        QFont font(QStringLiteral("Vazirmatn"));
        font.setPointSizeF(11.0);
        document.setDefaultFont(font);
        document.setDefaultStyleSheet(QStringLiteral("a { color: %1; text-decoration: underline; }").arg(p.link));
        for (const PdfImage &image : context.images)
            document.addResource(QTextDocument::ImageResource, QUrl(image.url), image.image);
        document.setHtml(html);
        document.print(&writer);
    }
    return output;
}
