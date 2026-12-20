#include "mermaidrenderer.h"

#include <QColor>
#include <QFile>
#include <QHash>
#include <QJSEngine>
#include <QJSValue>
#include <QPointF>
#include <QRegularExpression>
#include <QStringList>
#include <QVector>
#include <QtGlobal>
#include <cmath>
#include <cstring>

#include <algorithm>
#include <memory>

namespace {

QtMessageHandler g_previousHandler = nullptr;

void mermaidMessageFilter(QtMsgType type, const QMessageLogContext &context,
                          const QString &message)
{
    // ELK's minified bundle triggers verbose V4 variable-order warnings that
    // are harmless; keep stderr quiet without changing global logging rules.
    if (context.category
        && std::strcmp(context.category, "qt.qml.usedbeforedeclared") == 0) {
        return;
    }
    if (g_previousHandler)
        g_previousHandler(type, context, message);
}

struct MermaidEngine
{
    std::unique_ptr<QJSEngine> engine;
    QJSValue renderFn;
    bool initialized = false;
    QString initError;
    QHash<QString, MermaidRenderResult> cache;
    QStringList cacheOrder;
};

MermaidEngine &sharedEngine()
{
    // Intentionally leaked so the QJSEngine is not destroyed after the
    // application's QCoreApplication during shutdown.
    static MermaidEngine *state = new MermaidEngine();
    return *state;
}

bool ensureEngine(MermaidEngine &state)
{
    if (state.initialized)
        return state.renderFn.isCallable();
    state.initialized = true;

    QFile file(QStringLiteral(":/vendor/mermaid-renderer.js"));
    if (!file.open(QIODevice::ReadOnly)) {
        state.initError = QStringLiteral("Bundled Mermaid renderer is missing.");
        return false;
    }
    const QString source = QString::fromUtf8(file.readAll());
    if (source.isEmpty()) {
        state.initError = QStringLiteral("Bundled Mermaid renderer is empty.");
        return false;
    }

    state.engine = std::make_unique<QJSEngine>();
    QJSValue global = state.engine->globalObject();
    // The bundle expects a browser-like global object (ELK reads window for
    // Math/Date and the QJSEngine-compatible prelude resolves __root__).
    global.setProperty(QStringLiteral("__root__"), global);
    global.setProperty(QStringLiteral("window"), global);

    QJSValue console = state.engine->newObject();
    const QJSValue noop = state.engine->evaluate(QStringLiteral("(function () {})"));
    console.setProperty(QStringLiteral("log"), noop);
    console.setProperty(QStringLiteral("warn"), noop);
    console.setProperty(QStringLiteral("error"), noop);
    console.setProperty(QStringLiteral("info"), noop);
    global.setProperty(QStringLiteral("console"), console);

    g_previousHandler = qInstallMessageHandler(mermaidMessageFilter);
    const QJSValue evaluated = state.engine->evaluate(source, QStringLiteral("mermaid-renderer.js"));
    qInstallMessageHandler(g_previousHandler);
    g_previousHandler = nullptr;
    if (evaluated.isError()) {
        state.initError = QStringLiteral("Mermaid renderer failed to load: %1")
                              .arg(evaluated.toString());
        return false;
    }
    const QJSValue api = global.property(QStringLiteral("MermaidRender"));
    state.renderFn = api.property(QStringLiteral("renderMermaidSVG"));
    if (!state.renderFn.isCallable()) {
        state.initError = QStringLiteral("Mermaid renderer did not expose renderMermaidSVG.");
        return false;
    }
    return true;
}

QString colorValue(const QVariantMap &palette, const QString &key, const QString &fallback)
{
    const QString value = palette.value(key).toString().trimmed();
    if (!value.isEmpty()) {
        const QColor parsed(value);
        if (parsed.isValid())
            return parsed.name(QColor::HexRgb);
    }
    const QColor defaultColor(fallback);
    return defaultColor.isValid() ? defaultColor.name(QColor::HexRgb) : fallback;
}

QString mixColor(const QString &from, const QString &to, qreal amount)
{
    const QColor a(from);
    const QColor b(to);
    const qreal t = qBound(0.0, amount, 1.0);
    const auto channel = [t](int x, int y) {
        return qBound(0, qRound(x + (y - x) * t), 255);
    };
    const QColor mixed(channel(a.red(), b.red()),
                       channel(a.green(), b.green()),
                       channel(a.blue(), b.blue()));
    return mixed.name(QColor::HexRgb);
}

qreal svgNumber(const QRegularExpressionMatch &match, int group)
{
    bool ok = false;
    const qreal value = match.captured(group).toDouble(&ok);
    return ok && value > 0 ? value : 0;
}

QString inlineSvgColors(QString svg, const QVariantMap &palette)
{
    const QString bg = colorValue(palette, QStringLiteral("mermaidBg"),
                                  palette.value(QStringLiteral("previewSurface")).toString().isEmpty()
                                      ? QStringLiteral("#FFFDF9")
                                      : palette.value(QStringLiteral("previewSurface")).toString());
    const QString fg = colorValue(palette, QStringLiteral("mermaidFg"),
                                  palette.value(QStringLiteral("text")).toString().isEmpty()
                                      ? QStringLiteral("#0B2239")
                                      : palette.value(QStringLiteral("text")).toString());
    const QString line = colorValue(palette, QStringLiteral("mermaidLine"), QStringLiteral("#7C8B98"));
    const QString accent = colorValue(palette, QStringLiteral("mermaidAccent"),
                                      palette.value(QStringLiteral("accent")).toString().isEmpty()
                                          ? QStringLiteral("#B18A24")
                                          : palette.value(QStringLiteral("accent")).toString());
    const QString muted = colorValue(palette, QStringLiteral("mermaidMuted"),
                                     palette.value(QStringLiteral("secondary")).toString().isEmpty()
                                         ? QStringLiteral("#536273")
                                         : palette.value(QStringLiteral("secondary")).toString());
    const QString surface = colorValue(palette, QStringLiteral("mermaidSurface"), QStringLiteral("#F4F1E8"));
    const QString border = colorValue(palette, QStringLiteral("mermaidBorder"), QStringLiteral("#C6BEAD"));
    const QString font = palette.value(QStringLiteral("mermaidFont")).toString().trimmed().isEmpty()
                             ? QStringLiteral("Vazirmatn")
                             : palette.value(QStringLiteral("mermaidFont")).toString().trimmed();

    // Strip the generated stylesheet (@import of a web font and CSS custom
    // properties using color-mix), then inline concrete Eddora paper colors so
    // Qt's SVG renderer can draw the diagram without browser CSS support.
    static const QRegularExpression styleRe(QStringLiteral("<style\\b[^>]*>.*?</style>"),
                                            QRegularExpression::CaseInsensitiveOption
                                                | QRegularExpression::DotMatchesEverythingOption);
    svg.remove(styleRe);

    QVector<QPair<QString, QString>> replacements = {
        { QStringLiteral("--bg"), bg },
        { QStringLiteral("--fg"), fg },
        { QStringLiteral("--line"), line },
        { QStringLiteral("--accent"), accent },
        { QStringLiteral("--muted"), muted },
        { QStringLiteral("--surface"), surface },
        { QStringLiteral("--border"), border },
        { QStringLiteral("--_text"), fg },
        { QStringLiteral("--_text-sec"), muted },
        { QStringLiteral("--_text-muted"), muted },
        { QStringLiteral("--_text-faint"), mixColor(bg, fg, 0.25) },
        { QStringLiteral("--_line"), line },
        { QStringLiteral("--_arrow"), accent },
        { QStringLiteral("--_node-fill"), surface },
        { QStringLiteral("--_node-stroke"), border },
        { QStringLiteral("--_group-fill"), bg },
        { QStringLiteral("--_group-hdr"), mixColor(bg, fg, 0.05) },
        { QStringLiteral("--_inner-stroke"), mixColor(bg, fg, 0.12) },
        { QStringLiteral("--_key-badge"), mixColor(bg, fg, 0.10) },
    };
    // Longest names first so `--_text` never clips `--_text-sec`.
    std::sort(replacements.begin(), replacements.end(),
              [](const QPair<QString, QString> &a, const QPair<QString, QString> &b) {
                  return a.first.size() > b.first.size();
              });
    for (const auto &entry : replacements) {
        svg.replace(QStringLiteral("var(%1)").arg(entry.first), entry.second);
    }

    // Remove the remaining root style attribute and let SVG text inherit the
    // bundled UI/prose font.
    static const QRegularExpression rootStyleRe(QStringLiteral("(<svg\\b[^>]*?)\\sstyle=\"[^\"]*\""));
    svg.replace(rootStyleRe, QStringLiteral("\\1"));
    static const QRegularExpression svgOpenRe(QStringLiteral("<svg\\b"));
    svg.replace(svgOpenRe,
                QStringLiteral("<svg font-family=\"%1\"").arg(font.toHtmlEscaped()));
    return svg;
}

QString svgAttribute(const QString &attributes, const QString &name)
{
    const QRegularExpression re(
        QStringLiteral("(?:^|\\s)%1\\s*=\\s*\"([^\"]*)\"")
            .arg(QRegularExpression::escape(name)),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch match = re.match(attributes);
    return match.hasMatch() ? match.captured(1) : QString();
}

QString formatSvgNumber(qreal value)
{
    const qreal rounded = std::round(value * 100.0) / 100.0;
    if (std::abs(rounded) < 0.0001)
        return QStringLiteral("0");
    QString text = QString::number(rounded, 'f', 2);
    while (text.contains(QLatin1Char('.')) && text.endsWith(QLatin1Char('0')))
        text.chop(1);
    if (text.endsWith(QLatin1Char('.')))
        text.chop(1);
    return text;
}

struct SvgMarker
{
    QString id;
    qreal refX = 0;
    qreal refY = 0;
    bool autoOrient = false;
    bool reverseAtStart = false;
    QString tag;       // polygon or polyline
    QString points;
    QString attributes; // fill/stroke/... without points
};

QVector<QPointF> parseSvgPoints(const QString &text)
{
    static const QRegularExpression numberRe(
        QStringLiteral("[-+]?(?:\\d+\\.?\\d*|\\.\\d+)(?:[eE][-+]?\\d+)?"));
    QVector<QPointF> points;
    QVector<qreal> values;
    QRegularExpressionMatchIterator it = numberRe.globalMatch(text);
    while (it.hasNext())
        values.append(it.next().captured(0).toDouble());
    for (int i = 0; i + 1 < values.size(); i += 2)
        points.append(QPointF(values.at(i), values.at(i + 1)));
    return points;
}

// Qt's SVG renderer mishandles <marker> orientation and auto-start-reverse, so
// flowchart arrows came out pointing the wrong way. Expand every marker
// reference into a concrete polygon/polyline placed and rotated at the edge
// endpoint, then drop the marker definitions.
QString inlineSvgMarkers(QString svg)
{
    QHash<QString, SvgMarker> markers;
    static const QRegularExpression markerRe(
        QStringLiteral("<marker\\b([^>]*)>(.*?)</marker>"),
        QRegularExpression::CaseInsensitiveOption
            | QRegularExpression::DotMatchesEverythingOption);
    QRegularExpressionMatchIterator markerIt = markerRe.globalMatch(svg);
    while (markerIt.hasNext()) {
        const QRegularExpressionMatch match = markerIt.next();
        const QString attrs = match.captured(1);
        const QString inner = match.captured(2);
        SvgMarker marker;
        marker.id = svgAttribute(attrs, QStringLiteral("id"));
        if (marker.id.isEmpty())
            continue;
        marker.refX = svgAttribute(attrs, QStringLiteral("refX")).toDouble();
        marker.refY = svgAttribute(attrs, QStringLiteral("refY")).toDouble();
        const QString orient = svgAttribute(attrs, QStringLiteral("orient"));
        marker.autoOrient = orient.contains(QLatin1String("auto"));
        marker.reverseAtStart = orient.contains(QLatin1String("auto-start-reverse"));
        static const QRegularExpression shapeRe(
            QStringLiteral("<\\s*(polygon|polyline)\\b([^>]*)>"),
            QRegularExpression::CaseInsensitiveOption);
        const QRegularExpressionMatch shape = shapeRe.match(inner);
        if (!shape.hasMatch())
            continue;
        marker.tag = shape.captured(1).toLower();
        const QString shapeAttrs = shape.captured(2);
        marker.points = svgAttribute(shapeAttrs, QStringLiteral("points"));
        static const QRegularExpression attrRe(
            QStringLiteral("([A-Za-z_:][A-Za-z0-9_:.-]*)\\s*=\\s*\"([^\"]*)\""));
        QRegularExpressionMatchIterator attrIt = attrRe.globalMatch(shapeAttrs);
        QStringList kept;
        while (attrIt.hasNext()) {
            const QRegularExpressionMatch attr = attrIt.next();
            if (attr.captured(1).compare(QLatin1String("points"), Qt::CaseInsensitive) == 0)
                continue;
            kept.append(QStringLiteral("%1=\"%2\"").arg(attr.captured(1), attr.captured(2)));
        }
        marker.attributes = kept.join(QLatin1Char(' '));
        markers.insert(marker.id, marker);
    }
    if (markers.isEmpty())
        return svg;

    svg.remove(markerRe);
    static const QRegularExpression emptyDefsRe(QStringLiteral("<defs>\\s*</defs>"),
                                                QRegularExpression::CaseInsensitiveOption);
    svg.remove(emptyDefsRe);

    static const QRegularExpression markerRefRe(
        QStringLiteral("\\bmarker-(start|end)\\s*=\\s*\"url\\(#([^)]+)\\)\""),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression elementRe(
        QStringLiteral("<(?:polyline|line)\\b[^>]*>"),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression pointsAttrRe(
        QStringLiteral("\\bpoints\\s*=\\s*\"([^\"]*)\""),
        QRegularExpression::CaseInsensitiveOption);

    QString output;
    output.reserve(svg.size() + 512);
    int last = 0;
    QRegularExpressionMatchIterator it = elementRe.globalMatch(svg);
    while (it.hasNext()) {
        const QRegularExpressionMatch match = it.next();
        const QString tag = match.captured(0);
        QVector<QPair<QString, QString>> refs;
        QRegularExpressionMatchIterator refIt = markerRefRe.globalMatch(tag);
        while (refIt.hasNext()) {
            const QRegularExpressionMatch ref = refIt.next();
            refs.append({ ref.captured(1).toLower(), ref.captured(2) });
        }
        if (refs.isEmpty()) {
            output += svg.mid(last, match.capturedEnd() - last);
            last = match.capturedEnd();
            continue;
        }

        output += svg.mid(last, match.capturedStart() - last);
        QString cleaned = tag;
        cleaned.remove(markerRefRe);
        output += cleaned;

        QVector<QPointF> points;
        if (tag.startsWith(QLatin1String("<line"), Qt::CaseInsensitive)) {
            const auto attrNumber = [&tag](const QString &name) {
                return svgAttribute(tag, name).toDouble();
            };
            points.append(QPointF(attrNumber(QStringLiteral("x1")),
                                  attrNumber(QStringLiteral("y1"))));
            points.append(QPointF(attrNumber(QStringLiteral("x2")),
                                  attrNumber(QStringLiteral("y2"))));
        } else {
            const QRegularExpressionMatch pointsMatch = pointsAttrRe.match(tag);
            if (pointsMatch.hasMatch())
                points = parseSvgPoints(pointsMatch.captured(1));
        }
        if (points.size() < 2) {
            last = match.capturedEnd();
            continue;
        }

        qreal strokeWidth = svgAttribute(tag, QStringLiteral("stroke-width")).toDouble();
        if (strokeWidth <= 0)
            strokeWidth = 1.0;

        for (const auto &ref : refs) {
            const auto markerIt2 = markers.constFind(ref.second);
            if (markerIt2 == markers.constEnd())
                continue;
            const SvgMarker &marker = markerIt2.value();
            const bool atStart = ref.first == QLatin1String("start");

            QPointF vertex;
            QPointF neighbor;
            if (atStart) {
                vertex = points.first();
                neighbor = points.at(1);
                for (int i = 1; i < points.size(); ++i) {
                    if (points.at(i) != vertex) {
                        neighbor = points.at(i);
                        break;
                    }
                }
            } else {
                vertex = points.last();
                neighbor = points.at(points.size() - 2);
                for (int i = points.size() - 2; i >= 0; --i) {
                    if (points.at(i) != vertex) {
                        neighbor = points.at(i);
                        break;
                    }
                }
            }
            // Path direction at the endpoint: away from the start, or into the
            // end vertex. Marker orientation for auto-start-reverse flips only
            // marker-start references.
            const QPointF delta = atStart ? (neighbor - vertex) : (vertex - neighbor);
            const qreal length = std::hypot(delta.x(), delta.y());
            if (length <= 0.0001)
                continue;
            const qreal ux = delta.x() / length;
            const qreal uy = delta.y() / length;
            qreal cosAngle = ux;
            qreal sinAngle = uy;
            if (marker.autoOrient && atStart && marker.reverseAtStart) {
                cosAngle = -ux;
                sinAngle = -uy;
            }

            const QVector<QPointF> local = parseSvgPoints(marker.points);
            QStringList transformed;
            transformed.reserve(local.size());
            for (const QPointF &point : local) {
                const qreal a = (point.x() - marker.refX) * strokeWidth;
                const qreal b = (point.y() - marker.refY) * strokeWidth;
                const qreal x = vertex.x() + a * cosAngle - b * sinAngle;
                const qreal y = vertex.y() + a * sinAngle + b * cosAngle;
                transformed.append(formatSvgNumber(x) + QLatin1Char(',')
                                   + formatSvgNumber(y));
            }
            output += QStringLiteral("<%1 points=\"%2\" %3/>")
                          .arg(marker.tag, transformed.join(QLatin1Char(' ')),
                               marker.attributes);
        }
        last = match.capturedEnd();
    }
    output += svg.mid(last);
    return output;
}

} // namespace

MermaidRenderResult MermaidRenderer::render(const QString &code, const QVariantMap &palette)
{
    MermaidRenderResult result;
    const QString trimmed = code.trimmed();
    if (trimmed.isEmpty()) {
        result.error = QStringLiteral("Empty mermaid diagram");
        return result;
    }

    const QString bg = colorValue(palette, QStringLiteral("mermaidBg"),
                                  palette.value(QStringLiteral("previewSurface")).toString().isEmpty()
                                      ? QStringLiteral("#FFFDF9")
                                      : palette.value(QStringLiteral("previewSurface")).toString());
    const QString fg = colorValue(palette, QStringLiteral("mermaidFg"),
                                  palette.value(QStringLiteral("text")).toString().isEmpty()
                                      ? QStringLiteral("#0B2239")
                                      : palette.value(QStringLiteral("text")).toString());
    const QString line = colorValue(palette, QStringLiteral("mermaidLine"), QStringLiteral("#7C8B98"));
    const QString accent = colorValue(palette, QStringLiteral("mermaidAccent"),
                                      palette.value(QStringLiteral("accent")).toString().isEmpty()
                                          ? QStringLiteral("#B18A24")
                                          : palette.value(QStringLiteral("accent")).toString());
    const QString muted = colorValue(palette, QStringLiteral("mermaidMuted"),
                                     palette.value(QStringLiteral("secondary")).toString().isEmpty()
                                         ? QStringLiteral("#536273")
                                         : palette.value(QStringLiteral("secondary")).toString());
    const QString surface = colorValue(palette, QStringLiteral("mermaidSurface"), QStringLiteral("#F4F1E8"));
    const QString border = colorValue(palette, QStringLiteral("mermaidBorder"), QStringLiteral("#C6BEAD"));
    const QString font = palette.value(QStringLiteral("mermaidFont")).toString().trimmed().isEmpty()
                             ? QStringLiteral("Vazirmatn")
                             : palette.value(QStringLiteral("mermaidFont")).toString().trimmed();

    MermaidEngine &state = sharedEngine();
    const QString cacheKey = code + QChar(0x1f) + bg + fg + line + accent + muted + surface
                             + border + font;
    const auto cached = state.cache.constFind(cacheKey);
    if (cached != state.cache.constEnd())
        return cached.value();

    if (!ensureEngine(state)) {
        result.error = state.initError;
        return result;
    }

    QVariantMap options;
    options.insert(QStringLiteral("bg"), bg);
    options.insert(QStringLiteral("fg"), fg);
    options.insert(QStringLiteral("line"), line);
    options.insert(QStringLiteral("accent"), accent);
    options.insert(QStringLiteral("muted"), muted);
    options.insert(QStringLiteral("surface"), surface);
    options.insert(QStringLiteral("border"), border);
    options.insert(QStringLiteral("font"), font);
    options.insert(QStringLiteral("transparent"), true);

    QJSValueList args;
    args << QJSValue(code) << state.engine->toScriptValue(options);
    const QJSValue rendered = state.renderFn.call(args);
    if (rendered.isError()) {
        result.error = rendered.toString();
        if (result.error.isEmpty())
            result.error = QStringLiteral("Mermaid diagram could not be rendered.");
    } else {
        QString svg = rendered.toString().trimmed();
        if (svg.isEmpty()) {
            result.error = QStringLiteral("Mermaid diagram could not be rendered.");
        } else {
            svg = inlineSvgColors(svg, palette);
            svg = inlineSvgMarkers(svg);
            static const QRegularExpression sizeRe(QStringLiteral("<svg\\b[^>]*>"));
            const QRegularExpressionMatch openTag = sizeRe.match(svg);
            if (openTag.hasMatch()) {
                const QString tag = openTag.captured(0);
                static const QRegularExpression widthRe(QStringLiteral("\\bwidth=\"([0-9.]+)\""));
                static const QRegularExpression heightRe(QStringLiteral("\\bheight=\"([0-9.]+)\""));
                result.width = svgNumber(widthRe.match(tag), 1);
                result.height = svgNumber(heightRe.match(tag), 1);
            }
            result.svg = svg;
        }
    }

    // Keep recent diagrams cached; preview reparses the whole document on each
    // edit and should not re-run the JS layout for untouched diagrams.
    state.cache.insert(cacheKey, result);
    state.cacheOrder.append(cacheKey);
    while (state.cacheOrder.size() > 64) {
        const QString oldest = state.cacheOrder.takeFirst();
        state.cache.remove(oldest);
    }
    return result;
}
