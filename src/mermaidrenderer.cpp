#include "mermaidrenderer.h"

#include <QColor>
#include <QFile>
#include <QHash>
#include <QJSEngine>
#include <QJSValue>
#include <QRegularExpression>
#include <QStringList>
#include <QtGlobal>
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
