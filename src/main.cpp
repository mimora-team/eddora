#include <QGuiApplication>
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QDir>
#include <QFileInfo>
#include <QFontDatabase>
#include <QIcon>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlExpression>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QTimer>
#include <QUrl>

#include "appcontroller.h"
#include "documentcontroller.h"
#include "editorbridge.h"
#include "markdownparser.h"

namespace {

QPixmap makeWindowIcon()
{
    QPixmap pixmap(256, 256);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QLinearGradient gradient(0, 0, 256, 256);
    gradient.setColorAt(0.0, QColor(QStringLiteral("#F29B6E")));
    gradient.setColorAt(0.55, QColor(QStringLiteral("#D9674A")));
    gradient.setColorAt(1.0, QColor(QStringLiteral("#B4472F")));
    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawRoundedRect(QRectF(8, 8, 240, 240), 58, 58);

    // A simple open-book / folded-page mark.
    painter.setBrush(QColor(255, 250, 244, 245));
    QPainterPath leftPage;
    leftPage.moveTo(128, 86);
    leftPage.cubicTo(106, 68, 76, 64, 52, 70);
    leftPage.lineTo(52, 176);
    leftPage.cubicTo(78, 170, 106, 174, 128, 192);
    leftPage.cubicTo(150, 174, 178, 170, 204, 176);
    leftPage.lineTo(204, 70);
    leftPage.cubicTo(180, 64, 150, 68, 128, 86);
    leftPage.closeSubpath();
    painter.drawPath(leftPage);

    painter.setBrush(QColor(QStringLiteral("#C8553D")));
    QPainterPath rightPage;
    rightPage.moveTo(136, 92);
    rightPage.cubicTo(152, 80, 172, 78, 190, 82);
    rightPage.lineTo(190, 168);
    rightPage.cubicTo(172, 164, 152, 166, 136, 178);
    rightPage.closeSubpath();
    painter.drawPath(rightPage);

    painter.setPen(QPen(QColor(255, 250, 244, 235), 11, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    for (int row = 0; row < 3; ++row) {
        const qreal y = 106 + row * 22;
        QPainterPath line;
        line.moveTo(76, y);
        line.cubicTo(90, y - 4, 102, y - 2, 114, y + 6);
        painter.drawPath(line);
    }
    return pixmap;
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
            qWarning("Markdower: could not load font %s", qPrintable(font));
    }
}

} // namespace

int main(int argc, char *argv[])
{
    // The Basic style is fully customizable and keeps the chrome identical on
    // every platform; all visual styling lives in the QML theme.
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("Markdower"));
    QCoreApplication::setApplicationName(QStringLiteral("Markdower"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));
    QGuiApplication::setApplicationDisplayName(QStringLiteral("Markdower"));
    QGuiApplication::setWindowIcon(QIcon(makeWindowIcon()));

    QCommandLineParser cli;
    cli.setApplicationDescription(QStringLiteral("Markdower — a focused Markdown editor with first-class RTL support."));
    cli.addHelpOption();
    cli.addVersionOption();
    cli.addPositionalArgument(QStringLiteral("file"), QStringLiteral("Markdown file to open."));
    QCommandLineOption screenshotOption(QStringLiteral("screenshot"),
                                        QStringLiteral("Render the window, save a PNG to <path>, and exit."),
                                        QStringLiteral("path"));
    QCommandLineOption sampleOption(QStringLiteral("sample"),
                                    QStringLiteral("Load the bundled sample (fa or en)."),
                                    QStringLiteral("language"));
    QCommandLineOption themeOption(QStringLiteral("theme"),
                                   QStringLiteral("Override the theme for this run (dark or light)."),
                                   QStringLiteral("theme"));
    QCommandLineOption directionOption(QStringLiteral("direction"),
                                       QStringLiteral("Override text direction (auto, rtl or ltr)."),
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
    MarkdownParser markdownParser;
    EditorBridge editorBridge;

    if (cli.isSet(themeOption)) {
        const QString theme = cli.value(themeOption).toLower();
        if (theme == QLatin1String("light") || theme == QLatin1String("dark"))
            appController.setDark(theme == QLatin1String("dark"));
    }
    if (cli.isSet(directionOption))
        appController.setDirectionMode(cli.value(directionOption).toLower());
    if (cli.isSet(viewOption))
        appController.setViewMode(cli.value(viewOption).toLower());

    const QStringList positional = cli.positionalArguments();
    bool openedFile = false;
    if (!positional.isEmpty()) {
        const QString path = QDir::cleanPath(QFileInfo(positional.first()).absoluteFilePath());
        openedFile = documentController.loadFile(QUrl::fromLocalFile(path));
    }
    if (!openedFile) {
        QString sample = cli.isSet(sampleOption) ? cli.value(sampleOption).toLower() : QStringLiteral("fa");
        if (sample != QLatin1String("en"))
            sample = QStringLiteral("fa");
        documentController.loadWelcome(sample);
    }

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("App"), &appController);
    engine.rootContext()->setContextProperty(QStringLiteral("Doc"), &documentController);
    engine.rootContext()->setContextProperty(QStringLiteral("Parser"), &markdownParser);
    engine.rootContext()->setContextProperty(QStringLiteral("Editor"), &editorBridge);
    engine.loadFromModule(QStringLiteral("Markdower"), QStringLiteral("Main"));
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
                qWarning("Markdower: --eval failed: %s", qPrintable(expression.error().toString()));
        });
    }

    if (window && cli.isSet(screenshotOption)) {
        const QString path = QFileInfo(cli.value(screenshotOption)).absoluteFilePath();
        QTimer::singleShot(1800, &app, [window, path]() {
            const QImage image = window->grabWindow();
            if (!image.isNull())
                image.save(path);
            else
                qWarning("Markdower: screenshot capture failed");
            // Screenshot mode is non-interactive: bypass the unsaved-changes
            // guard so a dirty document can never block an automated exit.
            window->setProperty("forceClose", true);
            window->close();
            QCoreApplication::quit();
        });
    }

    return app.exec();
}
