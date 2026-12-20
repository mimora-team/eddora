#include <QGuiApplication>
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QDir>
#include <QFileInfo>
#include <QFontDatabase>
#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlExpression>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSvgRenderer>
#include <QTimer>
#include <QUrl>

#include "appcontroller.h"
#include "documentcontroller.h"
#include "documentexporter.h"
#include "editorbridge.h"
#include "markdownparser.h"
#include "previewmodel.h"

namespace {

QIcon makeWindowIcon()
{
    QPixmap pixmap(256, 256);
    pixmap.fill(Qt::transparent);
    QSvgRenderer renderer(QStringLiteral(":/icons/eddora-icon-dark.svg"));
    if (renderer.isValid()) {
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing, true);
        renderer.render(&painter, QRectF(0, 0, 256, 256));
    }
    return QIcon(pixmap);
}

void loadFonts()
{
    const QStringList fonts = {
        QStringLiteral(":/fonts/CormorantGaramond-Regular.ttf"),
        QStringLiteral(":/fonts/CormorantGaramond-Medium.ttf"),
        QStringLiteral(":/fonts/CormorantGaramond-SemiBold.ttf"),
        QStringLiteral(":/fonts/CormorantGaramond-Bold.ttf"),
        QStringLiteral(":/fonts/Vazirmatn-Regular.ttf"),
        QStringLiteral(":/fonts/Vazirmatn-Medium.ttf"),
        QStringLiteral(":/fonts/Vazirmatn-SemiBold.ttf"),
        QStringLiteral(":/fonts/Vazirmatn-Bold.ttf"),
        QStringLiteral(":/fonts/Vazirmatn-ExtraBold.ttf"),
        QStringLiteral(":/fonts/JetBrainsMono-Regular.ttf"),
        QStringLiteral(":/fonts/JetBrainsMono-Medium.ttf"),
        QStringLiteral(":/fonts/JetBrainsMono-Bold.ttf"),
    };
    for (const QString &font : fonts) {
        if (QFontDatabase::addApplicationFont(font) < 0)
            qWarning("Eddora: could not load font %s", qPrintable(font));
    }
}

} // namespace

int main(int argc, char *argv[])
{
    // The Basic style is fully customizable and keeps the chrome identical on
    // every platform; all visual styling lives in the QML theme.
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("Eddora"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("mimora.dev"));
    QCoreApplication::setApplicationName(QStringLiteral("Eddora"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.6.0"));
    QGuiApplication::setApplicationDisplayName(QStringLiteral("Eddora"));
    QGuiApplication::setDesktopFileName(QStringLiteral("dev.mimora.eddora"));
    QGuiApplication::setWindowIcon(makeWindowIcon());

    QCommandLineParser cli;
    cli.setApplicationDescription(QStringLiteral("Eddora — a focused Markdown editor with first-class RTL support."));
    cli.addHelpOption();
    cli.addVersionOption();
    cli.addPositionalArgument(QStringLiteral("file"), QStringLiteral("Markdown file to open."));
    QCommandLineOption screenshotOption(QStringLiteral("screenshot"),
                                        QStringLiteral("Render the window, save a PNG to <path>, and exit."),
                                        QStringLiteral("path"));
    QCommandLineOption sampleOption(QStringLiteral("sample"),
                                    QStringLiteral("Load an example document from the examples folder "
                                                   "beside the executable (ar or en)."),
                                    QStringLiteral("language"));
    QCommandLineOption themeOption(QStringLiteral("theme"),
                                   QStringLiteral("Override the theme for this run (dark or light)."),
                                   QStringLiteral("theme"));
    QCommandLineOption directionOption(QStringLiteral("direction"),
                                       QStringLiteral("Override editor direction (auto, rtl or ltr)."),
                                       QStringLiteral("direction"));
    QCommandLineOption viewOption(QStringLiteral("view"),
                                  QStringLiteral("Override view mode (edit, split or preview)."),
                                  QStringLiteral("mode"));
    QCommandLineOption sizeOption(QStringLiteral("size"),
                                  QStringLiteral("Set the initial window size, for example 1360x860."),
                                  QStringLiteral("WxH"));
    QCommandLineOption evalOption(QStringLiteral("eval"),
                                  QStringLiteral("Evaluate a QML expression on the main window after startup "
                                                 "(developer utility; combine with --screenshot)."),
                                  QStringLiteral("expression"));
    cli.addOption(screenshotOption);
    cli.addOption(sampleOption);
    cli.addOption(themeOption);
    cli.addOption(directionOption);
    cli.addOption(viewOption);
    cli.addOption(sizeOption);
    cli.addOption(evalOption);
    cli.process(app);

    loadFonts();

    AppController appController;
    DocumentController documentController;
    DocumentExporter documentExporter;
    MarkdownParser markdownParser;
    PreviewModel previewModel;
    EditorBridge editorBridge;

    if (cli.isSet(themeOption)) {
        const QString theme = cli.value(themeOption).toLower();
        if (theme == QLatin1String("light") || theme == QLatin1String("dark"))
            appController.setDark(theme == QLatin1String("dark"));
    }
    if (cli.isSet(directionOption))
        appController.setEditorDirectionMode(cli.value(directionOption).toLower());
    if (cli.isSet(viewOption))
        appController.setViewMode(cli.value(viewOption).toLower());

    bool restoredSession = false;
    const bool skipRestore = cli.isSet(sampleOption)
                             || (cli.isSet(screenshotOption) && !cli.positionalArguments().isEmpty());
    if (!skipRestore)
        restoredSession = documentController.restoreSession();

    const QStringList positional = cli.positionalArguments();
    bool openedFile = false;
    if (!positional.isEmpty()) {
        const QString path = QDir::cleanPath(QFileInfo(positional.first()).absoluteFilePath());
        if (restoredSession)
            openedFile = documentController.openFile(QUrl::fromLocalFile(path));
        else
            openedFile = documentController.loadFile(QUrl::fromLocalFile(path));
    }
    if (!openedFile && cli.isSet(sampleOption)) {
        QString sample = cli.value(sampleOption).toLower();
        if (sample != QLatin1String("en"))
            sample = QStringLiteral("ar");
        const QString examplePath =
            QDir(QCoreApplication::applicationDirPath())
                .filePath(QStringLiteral("examples/welcome-%1.md").arg(sample));
        if (QFileInfo::exists(examplePath)) {
            openedFile = documentController.loadFile(QUrl::fromLocalFile(examplePath));
        } else {
            qWarning("Eddora: example document not found: %s",
                     qPrintable(QDir::toNativeSeparators(examplePath)));
        }
    }
    if (!cli.isSet(screenshotOption)) {
        QObject::connect(&app, &QCoreApplication::aboutToQuit, &app,
                         [&documentController]() { documentController.saveSession(); });
    }

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("App"), &appController);
    engine.rootContext()->setContextProperty(QStringLiteral("Doc"), &documentController);
    engine.rootContext()->setContextProperty(QStringLiteral("Exporter"), &documentExporter);
    engine.rootContext()->setContextProperty(QStringLiteral("Parser"), &markdownParser);
    engine.rootContext()->setContextProperty(QStringLiteral("PreviewModel"), &previewModel);
    engine.rootContext()->setContextProperty(QStringLiteral("Editor"), &editorBridge);
    engine.loadFromModule(QStringLiteral("Eddora"), QStringLiteral("Main"));
    if (engine.rootObjects().isEmpty())
        return -1;

    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
    if (window && cli.isSet(sizeOption)) {
        static const QRegularExpression sizeRe(QStringLiteral("^(\\d{3,5})x(\\d{3,5})$"));
        const QRegularExpressionMatch m = sizeRe.match(cli.value(sizeOption).toLower());
        if (m.hasMatch())
            window->resize(m.captured(1).toInt(), m.captured(2).toInt());
    }

    if (window && cli.isSet(evalOption)) {
        const QString expressionText = cli.value(evalOption);
        QTimer::singleShot(250, &app, [&engine, window, expressionText]() {
            QQmlExpression expression(engine.rootContext(), window, expressionText);
            expression.evaluate();
            if (expression.hasError())
                qWarning("Eddora: --eval failed: %s", qPrintable(expression.error().toString()));
        });
    }

    if (window && cli.isSet(screenshotOption)) {
        const QString path = QFileInfo(cli.value(screenshotOption)).absoluteFilePath();
        QTimer::singleShot(1800, &app, [window, path]() {
            const QImage image = window->grabWindow();
            if (!image.isNull())
                image.save(path);
            else
                qWarning("Eddora: screenshot capture failed");
            // Screenshot mode is non-interactive: bypass the unsaved-changes
            // guard so a dirty document can never block an automated exit.
            window->setProperty("forceClose", true);
            window->close();
            QCoreApplication::quit();
        });
    }

    return app.exec();
}
