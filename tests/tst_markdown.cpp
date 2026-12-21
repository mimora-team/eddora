#include <QtTest>

#include <QBuffer>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QHostAddress>
#include <QImage>
#include <QSignalSpy>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>

#include "appcontroller.h"
#include "documentcontroller.h"
#include "documentexporter.h"
#include "markdownediting.h"
#include "markdownhighlighter.h"
#include "markdownparser.h"
#include "previewmodel.h"
#include "spellchecker.h"

namespace {

QVariantMap darkPalette()
{
    return {
        { QStringLiteral("text"), QStringLiteral("#F0ECE4") },
        { QStringLiteral("secondary"), QStringLiteral("#A9A49B") },
        { QStringLiteral("accent"), QStringLiteral("#EF8767") },
        { QStringLiteral("accentSoft"), QStringLiteral("#3B241D") },
        { QStringLiteral("link"), QStringLiteral("#62C7BD") },
        { QStringLiteral("inlineCode"), QStringLiteral("#F2A98A") },
        { QStringLiteral("inlineCodeBg"), QStringLiteral("#30231E") },
        { QStringLiteral("codeText"), QStringLiteral("#E8E3DA") },
        { QStringLiteral("monoFont"), QStringLiteral("JetBrains Mono") },
        { QStringLiteral("hlKeyword"), QStringLiteral("#E88CA9") },
        { QStringLiteral("hlString"), QStringLiteral("#9BD48A") },
        { QStringLiteral("hlNumber"), QStringLiteral("#F0B36A") },
        { QStringLiteral("hlComment"), QStringLiteral("#81808A") },
        { QStringLiteral("hlFunction"), QStringLiteral("#8BB9F2") },
        { QStringLiteral("hlTag"), QStringLiteral("#E88CA9") },
        { QStringLiteral("hlProperty"), QStringLiteral("#F0C27A") },
    };
}

QString blockHtml(const QVariant &block)
{
    return block.toMap().value(QStringLiteral("html")).toString();
}

QString examplePath(const QString &name)
{
    return QDir(QStringLiteral(EDDORA_SOURCE_DIR))
        .filePath(QStringLiteral("resources/samples/") + name);
}

} // namespace

class MarkdownTests : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        qputenv("EDDORA_TEST_SETTINGS", QDir::tempPath().toUtf8() + "/eddora-test-settings.ini");
    }

    void headingsAndParagraphs()
    {
        MarkdownParser parser;
        const QVariantList blocks = parser.parse(
            QStringLiteral("# Title\n\nHello **world**\n\nSub\n---"), darkPalette());
        QCOMPARE(blocks.size(), 3);
        QCOMPARE(blocks.at(0).toMap().value("type").toString(), QStringLiteral("heading"));
        QCOMPARE(blocks.at(0).toMap().value("level").toInt(), 1);
        QCOMPARE(blocks.at(0).toMap().value("line").toInt(), 0);
        QVERIFY(blockHtml(blocks.at(0)).contains("Title"));
        QCOMPARE(blocks.at(1).toMap().value("type").toString(), QStringLiteral("paragraph"));
        QCOMPARE(blocks.at(1).toMap().value("line").toInt(), 2);
        QVERIFY(blockHtml(blocks.at(1)).contains("<b>world</b>"));
        QCOMPARE(blocks.at(2).toMap().value("level").toInt(), 2);
        QCOMPARE(blocks.at(2).toMap().value("line").toInt(), 4);
    }

    void inlineFormatting()
    {
        MarkdownParser parser;
        const QVariantList blocks = parser.parse(
            QStringLiteral("**bold** *italic* ~~gone~~ `code` [link](https://example.com) [bad](javascript:alert(1)) <https://qt.io> snake_case_name"),
            darkPalette());
        QCOMPARE(blocks.size(), 1);
        const QString html = blockHtml(blocks.at(0));
        QVERIFY(html.contains("<b>bold</b>"));
        QVERIFY(html.contains("<i>italic</i>"));
        QVERIFY(html.contains("<s>gone</s>"));
        QVERIFY(html.contains("font-family:'JetBrains Mono'"));
        QVERIFY(html.contains("<a href=\"https://example.com\">link</a>"));
        QVERIFY(!html.contains("href=\"javascript:"));
        QVERIFY(html.contains("<a href=\"https://qt.io\">https://qt.io</a>"));
        QVERIFY(html.contains("snake_case_name"));
        QVERIFY(!html.contains("snake<i>"));
    }

    void escapesHtml()
    {
        MarkdownParser parser;
        const QVariantList blocks = parser.parse(QStringLiteral("<script>alert(\"x\")</script> & stuff"), darkPalette());
        const QString html = blockHtml(blocks.at(0));
        QVERIFY(!html.contains("<script>"));
        QVERIFY(html.contains("&lt;script&gt;"));
        QVERIFY(html.contains("&amp; stuff"));
    }

    void codeBlockStaysLtr()
    {
        MarkdownParser parser;
        const QString md = QStringLiteral("```qml\n// سلام\nRectangle {\n    width: 42\n}\n```\n");
        const QVariantList blocks = parser.parse(md, darkPalette());
        QCOMPARE(blocks.size(), 1);
        const QVariantMap block = blocks.at(0).toMap();
        QCOMPARE(block.value("type").toString(), QStringLiteral("code"));
        QCOMPARE(block.value("lang").toString(), QStringLiteral("qml"));
        QCOMPARE(block.value("code").toString(), QStringLiteral("// سلام\nRectangle {\n    width: 42\n}"));
        const QString html = block.value("html").toString();
        QVERIFY(html.startsWith(QStringLiteral("&#8206;")));
        QVERIFY(html.contains(QStringLiteral("<br/>&#8206;Rectangle")));
        QVERIFY(html.contains(QStringLiteral("color:#81808A"))); // comments
        QVERIFY(html.contains(QStringLiteral("&nbsp;&nbsp;&nbsp;&nbsp;<span style=\"color:#F0C27A;\">width</span>")));
        QVERIFY(html.contains(QStringLiteral("42")));
    }

    void highlightCodeLanguages()
    {
        MarkdownParser parser;
        const QString python = parser.highlightCode(
            QStringLiteral("def hello(name):\n    # greet\n    return f\"hi {name}\"\n\nprint(hello(\"world\"))"),
            QStringLiteral("python"), darkPalette());
        QVERIFY(python.contains(QStringLiteral(">def</span>")));
        QVERIFY(python.contains(QStringLiteral(">return</span>")));
        QVERIFY(python.contains(QStringLiteral(">#&nbsp;greet</span>")));
        QVERIFY(python.contains(QStringLiteral(">\"hi&nbsp;{name}\"</span>")));
        QVERIFY(python.contains(QStringLiteral(">hello</span>")));
        QVERIFY(python.contains(QStringLiteral(">print</span>")));

        const QString empty = parser.highlightCode(QString(), QStringLiteral("cpp"), darkPalette());
        QVERIFY(empty.isEmpty());
    }

    void listsAndTasks()
    {
        MarkdownParser parser;
        const QString md = QStringLiteral(
            "- first\n"
            "- second\n"
            "  - nested\n"
            "  - nested two\n"
            "- [x] done\n"
            "- [ ] open\n"
            "\n"
            "1. one\n"
            "1. two\n");
        const QVariantList blocks = parser.parse(md, darkPalette());
        QCOMPARE(blocks.size(), 2);

        const QVariantList items = blocks.at(0).toMap().value("items").toList();
        QCOMPARE(items.size(), 6);
        QCOMPARE(items.at(0).toMap().value("level").toInt(), 0);
        QCOMPARE(items.at(1).toMap().value("level").toInt(), 0);
        QCOMPARE(items.at(2).toMap().value("level").toInt(), 1);
        QCOMPARE(items.at(3).toMap().value("level").toInt(), 1);
        QCOMPARE(items.at(4).toMap().value("task").toBool(), true);
        QCOMPARE(items.at(4).toMap().value("checked").toBool(), true);
        QCOMPARE(items.at(5).toMap().value("checked").toBool(), false);
        QCOMPARE(items.at(5).toMap().value("level").toInt(), 0);

        const QVariantList ordered = blocks.at(1).toMap().value("items").toList();
        QCOMPARE(ordered.size(), 2);
        QCOMPARE(ordered.at(0).toMap().value("marker").toString(), QStringLiteral("1."));
        QCOMPARE(ordered.at(1).toMap().value("marker").toString(), QStringLiteral("2."));

        // List items carry absolute source line numbers for interactive tasks,
        // including lists nested inside block quotes.
        QCOMPARE(items.at(4).toMap().value("line").toInt(), 4);
        QCOMPARE(items.at(5).toMap().value("line").toInt(), 5);
        QCOMPARE(ordered.at(0).toMap().value("line").toInt(), 7);
        QCOMPARE(ordered.at(1).toMap().value("line").toInt(), 8);
        const QVariantList quoted = parser.parse(
            QStringLiteral("# Title\n\n> - [ ] quoted task"), darkPalette());
        QCOMPARE(quoted.size(), 2);
        const QVariantMap quotedList = quoted.at(1).toMap().value("blocks").toList().at(0).toMap();
        QCOMPARE(quotedList.value("items").toList().at(0).toMap().value("line").toInt(), 2);
    }

    void listEnterContinuesAndClearsOnEmpty()
    {
        using namespace MarkdownEditing;
        ListEnterResult result = listEnterAction(QStringLiteral("- item"), 6);
        QVERIFY(result.handled);
        QVERIFY(!result.clearLine);
        QCOMPARE(result.insertText, QStringLiteral("\n- "));
        QCOMPARE(result.cursorOffset, 3);

        result = listEnterAction(QStringLiteral("  * nested"), 10);
        QVERIFY(result.handled);
        QCOMPARE(result.insertText, QStringLiteral("\n  * "));

        result = listEnterAction(QStringLiteral("  2. second"), 11);
        QVERIFY(result.handled);
        QCOMPARE(result.insertText, QStringLiteral("\n  3. "));

        result = listEnterAction(QStringLiteral("1) first"), 8);
        QVERIFY(result.handled);
        QCOMPARE(result.insertText, QStringLiteral("\n2) "));

        result = listEnterAction(QStringLiteral("- [x] done"), 10);
        QVERIFY(result.handled);
        QCOMPARE(result.insertText, QStringLiteral("\n- [ ] "));
        QCOMPARE(result.cursorOffset, 7);

        result = listEnterAction(QStringLiteral("- item"), 3);
        QVERIFY(result.handled);
        QCOMPARE(result.insertText, QStringLiteral("\n- "));

        result = listEnterAction(QStringLiteral("- "), 2);
        QVERIFY(result.handled);
        QVERIFY(result.clearLine);
        QVERIFY(result.insertText.isEmpty());

        result = listEnterAction(QStringLiteral("  - [ ] "), 8);
        QVERIFY(result.handled);
        QVERIFY(result.clearLine);

        result = listEnterAction(QStringLiteral("plain line"), 10);
        QVERIFY(!result.handled);

        QCOMPARE(toggleTaskInLine(QStringLiteral("- [ ] task")), QStringLiteral("- [x] task"));
        QCOMPARE(toggleTaskInLine(QStringLiteral("- [x] task")), QStringLiteral("- [ ] task"));
        QCOMPARE(toggleTaskInLine(QStringLiteral("* [X] task")), QStringLiteral("* [ ] task"));
        QCOMPARE(toggleTaskInLine(QStringLiteral("  + [ ] nested")), QStringLiteral("  + [x] nested"));
        QCOMPARE(toggleTaskInLine(QStringLiteral("1. not a task")), QStringLiteral("1. not a task"));
        QCOMPARE(toggleTaskInLine(QStringLiteral("- plain")), QStringLiteral("- plain"));
    }

    void findAndReplaceMatches()
    {
        using namespace MarkdownEditing;
        FindOptions options;
        FindResult result = findMatches(QStringLiteral("One one ONE"), QStringLiteral("one"),
                                        QStringLiteral("x"), options);
        QCOMPARE(result.matches.size(), 3);
        QVERIFY(result.error.isEmpty());
        QCOMPARE(result.matches.at(0).start, 0);
        QCOMPARE(result.matches.at(1).start, 4);
        QCOMPARE(result.matches.at(2).start, 8);
        QCOMPARE(result.matches.at(0).replacement, QStringLiteral("x"));

        options.caseSensitive = true;
        result = findMatches(QStringLiteral("One one ONE"), QStringLiteral("one"),
                             QStringLiteral("x"), options);
        QCOMPARE(result.matches.size(), 1);
        QCOMPARE(result.matches.at(0).start, 4);

        options = FindOptions();
        options.wholeWord = true;
        result = findMatches(QStringLiteral("cat scatter cat."), QStringLiteral("cat"),
                             QStringLiteral("dog"), options);
        QCOMPARE(result.matches.size(), 2);
        QCOMPARE(result.matches.at(0).start, 0);
        QCOMPARE(result.matches.at(1).start, 12);

        options = FindOptions();
        options.regex = true;
        result = findMatches(QStringLiteral("item 12 and item 345"),
                             QStringLiteral("item\\s+(\\d+)"),
                             QStringLiteral("[$1]"), options);
        QCOMPARE(result.matches.size(), 2);
        QVERIFY(result.error.isEmpty());
        QCOMPARE(result.matches.at(0).replacement, QStringLiteral("[12]"));
        QCOMPARE(result.matches.at(1).replacement, QStringLiteral("[345]"));

        result = findMatches(QStringLiteral("alpha beta"),
                             QStringLiteral("(?<word>[a-z]+)"),
                             QStringLiteral("${word}-$&-$$-\\n"), options);
        QCOMPARE(result.matches.size(), 2);
        QCOMPARE(result.matches.at(0).replacement, QStringLiteral("alpha-alpha-$-\n"));

        // Literal replacements keep dollar signs untouched.
        options = FindOptions();
        result = findMatches(QStringLiteral("a a"), QStringLiteral("a"),
                             QStringLiteral("$1"), options);
        QCOMPARE(result.matches.size(), 2);
        QCOMPARE(result.matches.at(0).replacement, QStringLiteral("$1"));

        options.regex = true;
        result = findMatches(QStringLiteral("text"), QStringLiteral("("),
                             QString(), options);
        QVERIFY(result.matches.isEmpty());
        QVERIFY(!result.error.isEmpty());

        result = findMatches(QStringLiteral("text"), QString(), QString(), options);
        QVERIFY(result.matches.isEmpty());
        QVERIFY(result.error.isEmpty());
    }

    void blockQuoteIsRecursive()
    {
        MarkdownParser parser;
        const QString md = QStringLiteral(
            "> A quote with **bold**.\n"
            ">\n"
            "> - one\n"
            "> - two\n");
        const QVariantList blocks = parser.parse(md, darkPalette());
        QCOMPARE(blocks.size(), 1);
        QVariantMap quote = blocks.at(0).toMap();
        QCOMPARE(quote.value("type").toString(), QStringLiteral("quote"));
        const QVariantList children = quote.value("blocks").toList();
        QCOMPARE(children.size(), 2);
        QCOMPARE(children.at(0).toMap().value("type").toString(), QStringLiteral("paragraph"));
        QVERIFY(blockHtml(children.at(0)).contains("<b>bold</b>"));
        QCOMPARE(children.at(1).toMap().value("type").toString(), QStringLiteral("list"));
        QCOMPARE(children.at(1).toMap().value("items").toList().size(), 2);
    }

    void table()
    {
        MarkdownParser parser;
        const QString md = QStringLiteral(
            "| Name | Value | Notes |\n"
            "| :--- | :---: | ---: |\n"
            "| a | 1 | long note here |\n"
            "| b | 2 | another note |\n");
        const QVariantList blocks = parser.parse(md, darkPalette());
        QCOMPARE(blocks.size(), 1);
        const QVariantMap table = blocks.at(0).toMap();
        QCOMPARE(table.value("type").toString(), QStringLiteral("table"));
        QCOMPARE(table.value("headers").toList().size(), 3);
        QCOMPARE(table.value("aligns").toList().at(0).toString(), QStringLiteral("left"));
        QCOMPARE(table.value("aligns").toList().at(1).toString(), QStringLiteral("center"));
        QCOMPARE(table.value("aligns").toList().at(2).toString(), QStringLiteral("right"));
        QCOMPARE(table.value("rows").toList().size(), 2);
        const QVariantList firstRowCells = table.value("rows").toList().at(0).toMap().value("cells").toList();
        QCOMPARE(firstRowCells.size(), 3);
        QCOMPARE(firstRowCells.at(0).toString(), QStringLiteral("a"));
        double total = 0;
        for (const QVariant &w : table.value("weights").toList())
            total += w.toDouble();
        QVERIFY(qAbs(total - 1.0) < 0.0001);
    }

    void standaloneImageIsResolved()
    {
        MarkdownParser parser;
        const QString baseDir = QDir::tempPath() + QStringLiteral("/eddora-notes/");
        QVariantMap options;
        options.insert("baseUrl", QUrl::fromLocalFile(baseDir));
        const QVariantList blocks = parser.parse(QStringLiteral("![A diagram](images/diagram.png)"), darkPalette(), options);
        QCOMPARE(blocks.size(), 1);
        const QVariantMap image = blocks.at(0).toMap();
        QCOMPARE(image.value("type").toString(), QStringLiteral("image"));
        QCOMPARE(image.value("alt").toString(), QStringLiteral("A diagram"));
        const QString expected = QDir::cleanPath(baseDir + QStringLiteral("images/diagram.png"));
        QCOMPARE(QUrl(image.value("url").toString()).toLocalFile(), expected);
    }

    void paragraphDirectionDetection()
    {
        MarkdownParser parser;
        const QVariantList blocks = parser.parse(
            QStringLiteral("# عنوان\n\nHello world.\n\n## سلام\n\nEnglish paragraph.\n\n"
                           "- مرحبا\n- hello\n\n"
                           "> سلام\n>\n> English quote\n\n"
                           "```cpp\nint main() {}\n```"),
            darkPalette());
        QCOMPARE(blocks.size(), 7);

        QCOMPARE(blocks.at(0).toMap().value("rtl").toBool(), true);
        QCOMPARE(blocks.at(1).toMap().value("rtl").toBool(), false);
        QCOMPARE(blocks.at(2).toMap().value("rtl").toBool(), true);
        QCOMPARE(blocks.at(3).toMap().value("rtl").toBool(), false);

        const QVariantList items = blocks.at(4).toMap().value("items").toList();
        QCOMPARE(items.size(), 2);
        QCOMPARE(items.at(0).toMap().value("rtl").toBool(), true);
        QCOMPARE(items.at(1).toMap().value("rtl").toBool(), false);

        const QVariantList quoteBlocks = blocks.at(5).toMap().value("blocks").toList();
        QCOMPARE(quoteBlocks.size(), 2);
        QCOMPARE(quoteBlocks.at(0).toMap().value("rtl").toBool(), true);
        QCOMPARE(quoteBlocks.at(1).toMap().value("rtl").toBool(), false);

        QCOMPARE(blocks.at(6).toMap().value("rtl").toBool(), false);

        const QVariantList tableBlocks = parser.parse(
            QStringLiteral("| الاسم | القيمة |\n| --- | --- |\n| a | 1 |"), darkPalette());
        QCOMPARE(tableBlocks.size(), 1);
        QCOMPARE(tableBlocks.at(0).toMap().value("rtl").toBool(), true);
    }

    void previewModelUpdatesIncrementally()
    {
        MarkdownParser parser;
        PreviewModel model;
        QSignalSpy dataSpy(&model, &QAbstractItemModel::dataChanged);
        QSignalSpy resetSpy(&model, &QAbstractItemModel::modelReset);
        QSignalSpy insertSpy(&model, &QAbstractItemModel::rowsInserted);
        QSignalSpy removeSpy(&model, &QAbstractItemModel::rowsRemoved);

        const QVariantList initial = parser.parse(
            QStringLiteral("# Title\n\nOne\n\nTwo"), darkPalette());
        model.updateBlocks(initial);
        QCOMPARE(model.rowCount(), 3);
        QCOMPARE(insertSpy.count(), 1);

        // Editing one paragraph updates only that block, without resetting the
        // model or recreating every preview delegate.
        dataSpy.clear();
        resetSpy.clear();
        insertSpy.clear();
        const QVariantList edited = parser.parse(
            QStringLiteral("# Title\n\nOne changed\n\nTwo"), darkPalette());
        model.updateBlocks(edited);
        QCOMPARE(resetSpy.count(), 0);
        QCOMPARE(insertSpy.count(), 0);
        QCOMPARE(dataSpy.count(), 1);
        QCOMPARE(dataSpy.at(0).at(0).toModelIndex().row(), 1);
        QCOMPARE(dataSpy.at(0).at(1).toModelIndex().row(), 1);

        // A source-line-only shift keeps the same rendered blocks.
        dataSpy.clear();
        const QVariantList shifted = parser.parse(
            QStringLiteral("# Title\n\n\nOne changed\n\nTwo"), darkPalette());
        model.updateBlocks(shifted);
        QCOMPARE(resetSpy.count(), 0);
        QCOMPARE(dataSpy.count(), 0);

        // Adding a paragraph inserts only the affected row range.
        resetSpy.clear();
        insertSpy.clear();
        const QVariantList added = parser.parse(
            QStringLiteral("# Title\n\n\nOne changed\n\nNew\n\nTwo"), darkPalette());
        model.updateBlocks(added);
        QCOMPARE(resetSpy.count(), 0);
        QCOMPARE(dataSpy.count(), 0);
        QCOMPARE(insertSpy.count(), 1);
        QCOMPARE(model.rowCount(), 4);

        // Removing a paragraph removes only the affected row range.
        resetSpy.clear();
        insertSpy.clear();
        removeSpy.clear();
        model.updateBlocks(parser.parse(QStringLiteral("# Title\n\nTwo"), darkPalette()));
        QCOMPARE(resetSpy.count(), 0);
        QCOMPARE(insertSpy.count(), 0);
        QCOMPARE(removeSpy.count(), 1);
        QCOMPARE(model.rowCount(), 2);
    }

    void headingCollapseHidesSectionContent()
    {
        MarkdownParser parser;
        PreviewModel model;
        const QVariantList blocks = parser.parse(
            QStringLiteral("# One\n\nintro\n\n## Sub\n\nbody\n\n"
                           "# Two\n\nend\n\n### Empty tail\n\n## Last\n\nlast body"),
            darkPalette());
        QCOMPARE(blocks.size(), 9);

        QVariantList visible = model.applyHeadingCollapse(blocks, QVariantMap());
        QCOMPARE(visible.size(), 9);
        QVERIFY(visible.at(0).toMap().value("collapsible").toBool());
        QCOMPARE(visible.at(0).toMap().value("hiddenCount").toInt(), 3);
        QVERIFY(visible.at(2).toMap().value("collapsible").toBool());
        QCOMPARE(visible.at(2).toMap().value("hiddenCount").toInt(), 1);
        QVERIFY(!visible.at(6).toMap().value("collapsible").toBool());
        QVERIFY(!visible.at(6).toMap().value("headingKey").toString().isEmpty());

        const QString oneKey = visible.at(0).toMap().value("headingKey").toString();
        const QString subKey = visible.at(2).toMap().value("headingKey").toString();
        const QString twoKey = visible.at(4).toMap().value("headingKey").toString();

        // Collapsing an H2 hides only its own body.
        QVariantMap collapsed;
        collapsed.insert(subKey, true);
        visible = model.applyHeadingCollapse(blocks, collapsed);
        QCOMPARE(visible.size(), 8);
        QVERIFY(visible.at(2).toMap().value("collapsed").toBool());
        QVERIFY(blockHtml(visible.at(3)).contains("Two"));

        // Collapsing an H1 hides nested headings and their content until the
        // next heading at the same or a higher level.
        collapsed.clear();
        collapsed.insert(oneKey, true);
        visible = model.applyHeadingCollapse(blocks, collapsed);
        QCOMPARE(visible.size(), 6);
        QVERIFY(visible.at(0).toMap().value("collapsed").toBool());
        QVERIFY(blockHtml(visible.at(1)).contains("Two"));

        // A nested heading keeps its collapsed state while its parent section
        // is hidden, and respects it again once the parent expands.
        collapsed.insert(subKey, true);
        visible = model.applyHeadingCollapse(blocks, collapsed);
        QCOMPARE(visible.size(), 6);
        collapsed.remove(oneKey);
        visible = model.applyHeadingCollapse(blocks, collapsed);
        QCOMPARE(visible.size(), 8);
        QVERIFY(visible.at(2).toMap().value("collapsed").toBool());

        // Collapsing the last H1 hides everything through the end of the file.
        collapsed.clear();
        collapsed.insert(twoKey, true);
        visible = model.applyHeadingCollapse(blocks, collapsed);
        QCOMPARE(visible.size(), 5);
        QVERIFY(blockHtml(visible.at(4)).contains("Two"));
    }

    void mixedParagraphDirectionUsesMajority()
    {
        MarkdownParser parser;
        const QVariantList blocks = parser.parse(
            QStringLiteral("Start مرحبا بالعالم هذا نص عربي\n\n"
                           "مرحبا this is mostly an English sentence.\n\n"
                           "Alpha مرحبا\n\n"
                           "مرحبا Alpha"),
            darkPalette());
        QCOMPARE(blocks.size(), 4);
        QCOMPARE(blocks.at(0).toMap().value("rtl").toBool(), true);
        QCOMPARE(blocks.at(1).toMap().value("rtl").toBool(), false);
        // Equal counts fall back to the first strong directional letter.
        QCOMPARE(blocks.at(2).toMap().value("rtl").toBool(), false);
        QCOMPARE(blocks.at(3).toMap().value("rtl").toBool(), true);
    }

    void iconSourceTintsSvg()
    {
        AppController app;
        const QString source = app.iconSource(QStringLiteral("sun"), QColor(QStringLiteral("#B2C4D3")));
        QVERIFY(source.startsWith(QStringLiteral("data:image/svg+xml;base64,")));
        const QByteArray svg = QByteArray::fromBase64(
            source.mid(QStringLiteral("data:image/svg+xml;base64,").size()).toLatin1());
        QVERIFY(svg.contains("#b2c4d3"));
        QVERIFY(!svg.contains("currentColor"));
        QVERIFY(app.iconSource(QStringLiteral("../bad"), Qt::red).isEmpty());
        QVERIFY(app.iconSource(QStringLiteral("does-not-exist"), Qt::red).isEmpty());
    }

    void diagnosticsTextIncludesEnvironmentWithoutPaths()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QByteArray previous = qgetenv("EDDORA_TEST_SETTINGS");
        const QString settingsPath = dir.filePath(QStringLiteral("diagnostics.ini"));
        qputenv("EDDORA_TEST_SETTINGS", settingsPath.toUtf8());

        const QString previousVersion = QCoreApplication::applicationVersion();
        QCoreApplication::setApplicationVersion(QStringLiteral("9.9.9"));

        {
            AppController app;
            app.setDark(true);
            app.setViewMode(QStringLiteral("preview"));
            app.setEditorDirectionMode(QStringLiteral("rtl"));
            const QString diagnostics = app.diagnosticsText();
            const QStringList lines = diagnostics.split(QLatin1Char('\n'));
            QCOMPARE(lines.size(), 7);
            QCOMPARE(lines.at(0), QStringLiteral("Eddora 9.9.9"));
            QVERIFY(lines.at(1).startsWith(QStringLiteral("OS: ")));
            QVERIFY(lines.at(2).startsWith(QStringLiteral("Architecture: ")));
            QVERIFY(lines.at(3).startsWith(QStringLiteral("Qt: ")));
            QCOMPARE(lines.at(4), QStringLiteral("Theme: dark"));
            QCOMPARE(lines.at(5), QStringLiteral("View: read"));
            QCOMPARE(lines.at(6), QStringLiteral("Editor direction: rtl"));
            QVERIFY(!diagnostics.contains(dir.path(), Qt::CaseInsensitive));
            QVERIFY(!diagnostics.contains(QDir::currentPath(), Qt::CaseInsensitive));

            app.setDark(false);
            app.setViewMode(QStringLiteral("edit"));
            const QString other = app.diagnosticsText();
            QVERIFY(other.contains(QStringLiteral("Theme: light")));
            QVERIFY(other.contains(QStringLiteral("View: write")));
        }

        QCoreApplication::setApplicationVersion(previousVersion);
        if (previous.isEmpty())
            qunsetenv("EDDORA_TEST_SETTINGS");
        else
            qputenv("EDDORA_TEST_SETTINGS", previous);
    }

    void editorDirectionPersists()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QByteArray previous = qgetenv("EDDORA_TEST_SETTINGS");
        const QString settingsPath = dir.filePath(QStringLiteral("editor-direction.ini"));
        qputenv("EDDORA_TEST_SETTINGS", settingsPath.toUtf8());

        {
            AppController app;
            QCOMPARE(app.editorDirectionMode(), QStringLiteral("auto"));
            app.setEditorDirectionMode(QStringLiteral("ltr"));
            QCOMPARE(app.editorDirectionMode(), QStringLiteral("ltr"));
            app.setEditorDirectionMode(QStringLiteral("invalid"));
            QCOMPARE(app.editorDirectionMode(), QStringLiteral("ltr"));
        }

        {
            AppController restored;
            QCOMPARE(restored.editorDirectionMode(), QStringLiteral("ltr"));
        }

        if (previous.isEmpty())
            qunsetenv("EDDORA_TEST_SETTINGS");
        else
            qputenv("EDDORA_TEST_SETTINGS", previous);
    }

    void syncScrollPersists()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QByteArray previous = qgetenv("EDDORA_TEST_SETTINGS");
        const QString settingsPath = dir.filePath(QStringLiteral("sync-scroll.ini"));
        qputenv("EDDORA_TEST_SETTINGS", settingsPath.toUtf8());

        {
            AppController app;
            QCOMPARE(app.syncScroll(), false);
            app.toggleSyncScroll();
            QCOMPARE(app.syncScroll(), true);
        }

        {
            AppController restored;
            QCOMPARE(restored.syncScroll(), true);
            restored.setSyncScroll(false);
            QCOMPARE(restored.syncScroll(), false);
        }

        if (previous.isEmpty())
            qunsetenv("EDDORA_TEST_SETTINGS");
        else
            qputenv("EDDORA_TEST_SETTINGS", previous);
    }

    void windowStatePersists()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QByteArray previous = qgetenv("EDDORA_TEST_SETTINGS");
        const QString settingsPath = dir.filePath(QStringLiteral("window-state.ini"));
        qputenv("EDDORA_TEST_SETTINGS", settingsPath.toUtf8());

        {
            AppController app;
            const QVariantMap initial = app.windowState();
            QCOMPARE(initial.value("width").toInt(), 0);
            QCOMPARE(initial.value("height").toInt(), 0);
            QCOMPARE(initial.value("maximized").toBool(), false);

            app.saveWindowState(1280, 720, true);
            app.saveWindowState(0, -10, false);
        }

        {
            AppController restored;
            const QVariantMap state = restored.windowState();
            QCOMPARE(state.value("width").toInt(), 1280);
            QCOMPARE(state.value("height").toInt(), 720);
            QCOMPARE(state.value("maximized").toBool(), true);
        }

        if (previous.isEmpty())
            qunsetenv("EDDORA_TEST_SETTINGS");
        else
            qputenv("EDDORA_TEST_SETTINGS", previous);
    }

    void exampleDocumentsLoadFromFiles()
    {
        QVERIFY(!QFile::exists(QStringLiteral(":/samples/welcome-ar.md")));
        QVERIFY(!QFile::exists(QStringLiteral(":/samples/welcome-en.md")));

        DocumentController doc;
        QVERIFY(doc.loadFile(QUrl::fromLocalFile(examplePath(QStringLiteral("welcome-ar.md")))));
        QCOMPARE(doc.fileName(), QStringLiteral("welcome-ar.md"));
        QVERIFY(doc.autoRtl());
        QVERIFY(doc.wordCount() > 40);
        QVERIFY(doc.lineCount() > 20);
        QVERIFY(!doc.dirty());

        DocumentController english;
        QVERIFY(english.loadFile(QUrl::fromLocalFile(examplePath(QStringLiteral("welcome-en.md")))));
        QCOMPARE(english.fileName(), QStringLiteral("welcome-en.md"));
        QVERIFY(!english.autoRtl());
    }

    void documentStatsAndAutoDirection()
    {
        DocumentController doc;
        QVERIFY(doc.loadFile(QUrl::fromLocalFile(examplePath(QStringLiteral("welcome-en.md")))));
        QVERIFY(!doc.autoRtl());
        QVERIFY(doc.wordCount() > 50);
        QVERIFY(doc.lineCount() > 10);
        QVERIFY(!doc.dirty());

        doc.updateText(QStringLiteral("سلام دنیا\nاین یک متن آزمایشی است."));
        QVERIFY(doc.autoRtl());
        QVERIFY(doc.dirty());
        QCOMPARE(doc.wordCount(), 7);
        QCOMPARE(doc.lineCount(), 2);

        doc.updateText(QStringLiteral("This is an English sentence."));
        QVERIFY(!doc.autoRtl());
        QCOMPARE(doc.wordCount(), 5);
    }

    void documentSaveAndLoad()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("note"));

        DocumentController doc;
        doc.newDocument();
        doc.updateText(QStringLiteral("# سلام\n\nمتن آزمایشی"));
        QVERIFY(doc.saveFile(QUrl::fromLocalFile(path)));
        const QString expectedPath = QDir(dir.path()).absoluteFilePath("note.md");
        QCOMPARE(doc.filePath(), expectedPath);
        QVERIFY(!doc.dirty());
        QVERIFY(QFileInfo::exists(expectedPath));

        DocumentController other;
        other.newDocument();
        QVERIFY(other.loadFile(QUrl::fromLocalFile(expectedPath)));
        QCOMPARE(other.text(), doc.text());
        QVERIFY(other.autoRtl());
        QCOMPARE(other.fileName(), QStringLiteral("note.md"));

        // A CRLF document must load clean, normalised to LF so the QML
        // TextArea does not immediately report an edit.
        const QString crlfPath = dir.filePath(QStringLiteral("crlf.md"));
        QFile crlfFile(crlfPath);
        QVERIFY(crlfFile.open(QIODevice::WriteOnly));
        crlfFile.write("\xEF\xBB\xBF# Title\r\n\r\nBody line\r\n");
        crlfFile.close();

        DocumentController windowsDoc;
        windowsDoc.newDocument();
        QVERIFY(windowsDoc.loadFile(QUrl::fromLocalFile(crlfPath)));
        QCOMPARE(windowsDoc.text(), QStringLiteral("# Title\n\nBody line\n"));
        QVERIFY(!windowsDoc.dirty());
        QCOMPARE(windowsDoc.lineCount(), 4);
    }

    void multiTabDocumentsKeepIndependentState()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        DocumentController doc;
        QVERIFY(doc.loadFile(QUrl::fromLocalFile(examplePath(QStringLiteral("welcome-en.md")))));
        QCOMPARE(doc.tabCount(), 1);
        doc.updateText(QStringLiteral("First tab"));

        doc.newTab();
        QCOMPARE(doc.tabCount(), 2);
        QCOMPARE(doc.currentTab(), 1);
        QVERIFY(doc.text().isEmpty());
        QVERIFY(!doc.dirty());
        doc.updateText(QStringLiteral("Second tab"));
        QCOMPARE(doc.dirtyTabCount(), 2);
        QCOMPARE(doc.tabs().size(), 2);
        const QVariantMap secondTab = doc.tabs().at(1).toMap();
        QCOMPARE(secondTab.value("fileName").toString(), QStringLiteral("Untitled.md"));
        QVERIFY(secondTab.value("dirty").toBool());
        QVERIFY(secondTab.value("active").toBool());
        QVERIFY(!doc.tabs().at(0).toMap().value("active").toBool());

        doc.selectTab(0);
        QCOMPARE(doc.currentTab(), 0);
        QCOMPARE(doc.text(), QStringLiteral("First tab"));
        QVERIFY(doc.tabs().at(0).toMap().value("active").toBool());

        const QString firstPath = dir.filePath(QStringLiteral("first"));
        QVERIFY(doc.saveFile(QUrl::fromLocalFile(firstPath)));
        QCOMPARE(doc.tabs().at(0).toMap().value("fileName").toString(), QStringLiteral("first.md"));
        QVERIFY(!doc.tabs().at(0).toMap().value("dirty").toBool());
        QCOMPARE(doc.dirtyTabCount(), 1);

        // Discarding marks only the active tab clean without erasing its text.
        doc.selectTab(1);
        QVERIFY(doc.dirty());
        doc.discardChanges();
        QVERIFY(!doc.dirty());
        QCOMPARE(doc.text(), QStringLiteral("Second tab"));
        QCOMPARE(doc.dirtyTabCount(), 0);
        doc.selectTab(0);

        // Opening an already-open file focuses its existing tab.
        QVERIFY(doc.openFilePath(QDir(dir.path()).absoluteFilePath(QStringLiteral("first.md"))));
        QCOMPARE(doc.currentTab(), 0);
        QCOMPARE(doc.tabCount(), 2);

        // Opening a new file adds a tab and keeps the others intact.
        const QString secondPath = dir.filePath(QStringLiteral("second.md"));
        QFile secondFile(secondPath);
        QVERIFY(secondFile.open(QIODevice::WriteOnly));
        secondFile.write("\xD8\xB3\xD9\x84\xD8\xA7\xD9\x85 \xD8\xAF\xD9\x86\xDB\x8C\xD8\xA7");
        secondFile.close();
        QVERIFY(doc.openFile(QUrl::fromLocalFile(secondPath)));
        QCOMPARE(doc.tabCount(), 3);
        QCOMPARE(doc.fileName(), QStringLiteral("second.md"));
        QVERIFY(doc.autoRtl());
        QCOMPARE(doc.tabs().at(1).toMap().value("fileName").toString(), QStringLiteral("Untitled.md"));

        // Closing the active tab activates a neighbour; closing every tab
        // leaves a fresh untitled document rather than an empty window.
        const int active = doc.currentTab();
        QVERIFY(doc.closeTab(active));
        QCOMPARE(doc.tabCount(), 2);
        QVERIFY(doc.closeTab(0));
        QVERIFY(doc.closeTab(0));
        QCOMPARE(doc.tabCount(), 1);
        QVERIFY(doc.text().isEmpty());
        QVERIFY(!doc.dirty());
        QCOMPARE(doc.currentTab(), 0);
    }

    void sessionTabsPersistAndRestore()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QByteArray previous = qgetenv("EDDORA_TEST_SETTINGS");
        const QString settingsPath = dir.filePath(QStringLiteral("session-tabs.ini"));
        qputenv("EDDORA_TEST_SETTINGS", settingsPath.toUtf8());

        const QString cleanPath = dir.filePath(QStringLiteral("clean.md"));
        {
            QFile cleanFile(cleanPath);
            QVERIFY(cleanFile.open(QIODevice::WriteOnly));
            cleanFile.write("# Clean\n\nOriginal content\n");
            cleanFile.close();
        }

        {
            DocumentController doc;
            QVERIFY(doc.loadFile(QUrl::fromLocalFile(cleanPath)));
            doc.newTab();
            doc.updateText(QStringLiteral("Unsaved draft"));
            doc.newTab();
            doc.updateText(QStringLiteral("Second draft"));
            doc.newTab();
            doc.updateText(QStringLiteral("Discard me"));
            doc.discardChanges();
            doc.selectTab(0);
            QCOMPARE(doc.dirtyTabCount(), 2);
            doc.saveSession();

            // A clean file tab should reload from disk on the next launch.
            QFile cleanFile(cleanPath);
            QVERIFY(cleanFile.open(QIODevice::WriteOnly));
            cleanFile.write("# Clean\n\nUpdated on disk\n");
            cleanFile.close();
        }

        {
            DocumentController restored;
            QVERIFY(restored.restoreSession());
            QCOMPARE(restored.tabCount(), 4);
            QCOMPARE(restored.currentTab(), 0);
            QCOMPARE(restored.fileName(), QStringLiteral("clean.md"));
            QCOMPARE(restored.text(), QStringLiteral("# Clean\n\nUpdated on disk\n"));
            QVERIFY(!restored.dirty());
            QCOMPARE(restored.dirtyTabCount(), 2);

            restored.selectTab(1);
            QCOMPARE(restored.text(), QStringLiteral("Unsaved draft"));
            QVERIFY(restored.dirty());
            QCOMPARE(restored.fileName(), QStringLiteral("Untitled.md"));

            restored.selectTab(2);
            QCOMPARE(restored.text(), QStringLiteral("Second draft"));
            QVERIFY(restored.dirty());

            // Discarded untitled edits do not come back as ghost content.
            restored.selectTab(3);
            QVERIFY(restored.text().isEmpty());
            QVERIFY(!restored.dirty());
        }

        {
            // An empty settings file has no session to restore.
            qputenv("EDDORA_TEST_SETTINGS", dir.filePath(QStringLiteral("empty-session.ini")).toUtf8());
            DocumentController fresh;
            QVERIFY(!fresh.restoreSession());
            QCOMPARE(fresh.tabCount(), 1);
            QVERIFY(fresh.text().isEmpty());
        }

        if (previous.isEmpty())
            qunsetenv("EDDORA_TEST_SETTINGS");
        else
            qputenv("EDDORA_TEST_SETTINGS", previous);
    }

    void suggestedExportPath()
    {
        DocumentController doc;
        QVERIFY(doc.loadFile(QUrl::fromLocalFile(examplePath(QStringLiteral("welcome-ar.md")))));
        const QUrl url = doc.suggestedExportUrl("html");
        QVERIFY(url.isLocalFile());
        QCOMPARE(QFileInfo(url.toLocalFile()).fileName(), QStringLiteral("welcome-ar.html"));
        QCOMPARE(QFileInfo(doc.suggestedExportUrl(".PDF").toLocalFile()).suffix(),
                 QStringLiteral("pdf"));
    }

    void mermaidArrowheadsFollowEdgeDirection()
    {
        MarkdownParser parser;
        const QString md = QStringLiteral(
            "```mermaid\n"
            "flowchart TD\n"
            "  A[Push] --> B{Tests pass?}\n"
            "  B -->|Yes| C[Deploy]\n"
            "  B -->|No| D[Fix]\n"
            "```\n");
        const QVariantList blocks = parser.parse(md, darkPalette());
        QCOMPARE(blocks.size(), 1);
        const QString svg = blocks.at(0).toMap().value("svg").toString();
        QVERIFY(!svg.isEmpty());
        // Qt's SVG engine renders <marker> arrowheads sideways, so the
        // renderer expands markers into oriented polygons. The first edge
        // goes straight down and its arrow must point down as well.
        QVERIFY(!svg.contains(QStringLiteral("<marker")));
        QVERIFY(!svg.contains(QStringLiteral("marker-end")));
        QVERIFY(!svg.contains(QStringLiteral("marker-start")));
        QVERIFY(!svg.contains(QStringLiteral("url(#")));
        QVERIFY(svg.contains(QStringLiteral(
            "points=\"134.39,117.9 131.89,125.9 129.39,117.9\"")));
    }

    void mermaidDiagramsRenderOffline()
    {
        MarkdownParser parser;
        const QString md = QStringLiteral(
            "# Architecture\n\n"
            "```mermaid\n"
            "graph TD\n"
            "  A[Start] --> B{Decision}\n"
            "  B -->|Yes| C[Done]\n"
            "  B -->|No| A\n"
            "```\n\n"
            "```mermaid\n"
            "sequenceDiagram\n"
            "  Alice->>Bob: Hello\n"
            "  Bob-->>Alice: Hi\n"
            "```");
        const QVariantList blocks = parser.parse(md, darkPalette());
        QCOMPARE(blocks.size(), 3);

        const QVariantMap flowchart = blocks.at(1).toMap();
        QCOMPARE(flowchart.value("type").toString(), QStringLiteral("mermaid"));
        QCOMPARE(flowchart.value("lang").toString(), QStringLiteral("mermaid"));
        QVERIFY(flowchart.value("error").toString().isEmpty());
        QVERIFY(flowchart.value("svgWidth").toReal() > 0);
        QVERIFY(flowchart.value("svgHeight").toReal() > 0);
        const QString svg = flowchart.value("svg").toString();
        QVERIFY(svg.startsWith(QStringLiteral("<svg")));
        QVERIFY(svg.contains(QStringLiteral("font-family=\"Vazirmatn\"")));
        QVERIFY(!svg.contains(QStringLiteral("@import")));
        QVERIFY(!svg.contains(QStringLiteral("color-mix")));
        QVERIFY(!svg.contains(QStringLiteral("var(--")));
        QVERIFY(!svg.contains(QStringLiteral("<marker")));
        QVERIFY(!svg.contains(QStringLiteral("marker-end")));
        QVERIFY(!svg.contains(QStringLiteral("url(#")));
        QVERIFY(svg.contains(QStringLiteral("#fffdf9")));
        QVERIFY(svg.contains(QStringLiteral("#b18a24")));
        QVERIFY(flowchart.value("svgUrl").toString().startsWith(
            QStringLiteral("data:image/svg+xml;base64,")));
        const QByteArray encoded = flowchart.value("svgUrl").toString()
                                       .mid(QStringLiteral("data:image/svg+xml;base64,").size())
                                       .toLatin1();
        QCOMPARE(QString::fromUtf8(QByteArray::fromBase64(encoded)), svg);

        const QVariantMap sequence = blocks.at(2).toMap();
        QCOMPARE(sequence.value("type").toString(), QStringLiteral("mermaid"));
        QVERIFY(sequence.value("error").toString().isEmpty());
        QVERIFY(sequence.value("svg").toString().contains(QStringLiteral("<svg")));

        // Invalid or unsupported Mermaid input keeps the source fallback.
        const QVariantList invalid = parser.parse(
            QStringLiteral("```mermaid\ngantt\n  title Broken\n```"), darkPalette());
        QCOMPARE(invalid.size(), 1);
        const QVariantMap failed = invalid.at(0).toMap();
        QCOMPARE(failed.value("type").toString(), QStringLiteral("mermaid"));
        QVERIFY(failed.value("svg").toString().isEmpty());
        QVERIFY(!failed.value("error").toString().isEmpty());
        QVERIFY(failed.value("svgUrl").toString().isEmpty());
    }

    void exportHtmlIsSelfContained()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString imagePath = dir.filePath(QStringLiteral("dot.png"));
        QImage dot(4, 4, QImage::Format_ARGB32);
        dot.fill(QColor(QStringLiteral("#D4AF37")));
        QVERIFY(dot.save(imagePath));

        const QString markdown = QStringLiteral(
            "# Exported Title\n\n"
            "## عنوان عربي\n\n"
            "A **bold** [link](https://example.com) and ![dot](dot).\n\n"
            "![dot](dot.png)\n\n"
            "```cpp\nint answer = 42;\n```\n\n"
            "```mermaid\n"
            "graph LR\n"
            "  Write[Write] --> Preview[Preview]\n"
            "```\n\n"
            "> A quote with *style*.\n\n"
            "- one\n"
            "  - nested\n"
            "- [x] done\n"
            "- [ ] open\n\n"
            "1. first\n"
            "2. second\n\n"
            "| Name | Value |\n"
            "| :--- | ---: |\n"
            "| a | 1 |\n\n"
            "---\n");

        const QString outputPath = dir.filePath(QStringLiteral("saga.html"));
        DocumentExporter exporter;
        QVERIFY(exporter.exportHtml(markdown,
                                    QUrl::fromLocalFile(dir.path() + QLatin1Char('/')),
                                    QUrl::fromLocalFile(outputPath)));
        QFile file(outputPath);
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QString html = QString::fromUtf8(file.readAll());
        QVERIFY(html.startsWith(QStringLiteral("<!DOCTYPE html>")));
        QVERIFY(html.contains(QStringLiteral("<title>saga</title>")));
        QVERIFY(html.contains(QStringLiteral("data:image/png;base64,")));
        QVERIFY(html.count(QStringLiteral("data:image/png;base64,")) >= 2);
        QVERIFY(!html.contains(QStringLiteral("src=\"file:")));
        QVERIFY(!html.contains(QStringLiteral("src=\"dot.png\"")));
        QVERIFY(html.contains(QStringLiteral("<h1 class=\"display\"")));
        QVERIFY(html.contains(QStringLiteral("dir=\"rtl\"")));
        QVERIFY(html.contains(QStringLiteral("nordic-rule")));
        QVERIFY(html.contains(QStringLiteral("href=\"https://example.com\"")));
        QVERIFY(html.contains(QStringLiteral("class=\"code-card\"")));
        QVERIFY(html.contains(QStringLiteral("<figure class=\"mermaid-card\"")));
        QVERIFY(html.contains(QStringLiteral("<svg")));
        QVERIFY(!html.contains(QStringLiteral("@import url('https://fonts.googleapis.com")));
        QVERIFY(html.contains(QStringLiteral("<blockquote")));
        QVERIFY(html.contains(QStringLiteral("<ul")));
        QVERIFY(html.contains(QStringLiteral("<ol")));
        QVERIFY(html.contains(QStringLiteral("task-box checked")));
        QVERIFY(html.contains(QStringLiteral("<table>")));
        QVERIFY(html.contains(QStringLiteral("#16466B")));
    }

    void exportPdfProducesDocument()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString imagePath = dir.filePath(QStringLiteral("stamp.png"));
        QImage stamp(24, 12, QImage::Format_ARGB32);
        stamp.fill(QColor(QStringLiteral("#16466B")));
        QVERIFY(stamp.save(imagePath));

        const QString markdown = QStringLiteral(
            "# عنوان التقرير\n\n"
            "مقدمة قصيرة مع **نص عريض** و[رابط](https://example.com).\n\n"
            "![stamp](stamp)\n\n"
            "```python\ndef greet(name):\n    return name\n```\n\n"
            "```mermaid\ngraph TD\n  Plan[Plan] --> Ship[Ship]\n```\n\n"
            "- عنصر أول\n- عنصر ثان\n\n"
            "| الاسم | القيمة |\n| --- | --- |\n| a | 1 |\n");

        const QString outputPath = dir.filePath(QStringLiteral("report.pdf"));
        DocumentExporter exporter;
        QVERIFY(exporter.exportPdf(markdown,
                                   QUrl::fromLocalFile(dir.path() + QLatin1Char('/')),
                                   QUrl::fromLocalFile(outputPath)));
        QFile file(outputPath);
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QByteArray pdf = file.readAll();
        QVERIFY(pdf.startsWith("%PDF-"));
        QVERIFY(pdf.contains("startxref"));
        QVERIFY(pdf.size() > 2000);
        QVERIFY(pdf.contains("/Subtype /Image"));
    }

    void spellingDictionaryAndProtectedRanges()
    {
        SpellChecker checker;
        QVERIFY(checker.isCorrect(QStringLiteral("hello")));
        QVERIFY(checker.isCorrect(QStringLiteral("Markdown")));
        QVERIFY(checker.isCorrect(QStringLiteral("don't")));
        QVERIFY(checker.isCorrect(QStringLiteral("Eddora")));
        // Use a misspelling that is not a valid word in another Latin-script
        // dictionary: native macOS spell services check all auto-detected
        // language candidates, and a short typo like "tset" is valid in some.
        const QString misspelled = QStringLiteral("recieve");
        QVERIFY(!checker.isCorrect(misspelled));
        QVERIFY(checker.isCorrect(QStringLiteral("كتاب")));

        const QString sample =
            QStringLiteral("A %1 in `%1` and [link](https://%1.example) and قلم.").arg(misspelled);
        const int codeStart = sample.indexOf(QStringLiteral("`%1`").arg(misspelled)) + 1;
        const QString linkText = QStringLiteral("https://%1.example").arg(misspelled);
        const int linkStart = sample.indexOf(linkText);
        const int linkLength = int(linkText.size());
        const QVector<SpellChecker::Issue> issues = checker.findIssues(
            sample, 0, -1,
            { { codeStart, codeStart + int(misspelled.size()) },
              { linkStart, linkStart + linkLength } });
        QStringList issueWords;
        for (const SpellChecker::Issue &issue : issues)
            issueWords.append(issue.word);
        QVERIFY2(issues.size() == 1, qPrintable(issueWords.join(QStringLiteral(","))));
        QCOMPARE(issues.first().word, misspelled);

        QTextDocument document;
        MarkdownHighlighter highlighter(&document);
        document.setPlainText(QStringLiteral(
            "# Good heading\n\n"
            "A %1 with `wrongg` and [link](https://exmple.com/bad) and **boldd**.\n\n"
            "```js\n"
            "const wrongg = 1;\n"
            "```\n").arg(misspelled));
        highlighter.rehighlight();
        QCOMPARE(highlighter.spellingIssueCount(), 2);

        highlighter.setSpellCheckEnabled(false);
        highlighter.rehighlight();
        QCOMPARE(highlighter.spellingIssueCount(), 0);

        QVERIFY(!SpellChecker::availableLanguages().isEmpty());
        QCOMPARE(SpellChecker::languageName(QStringLiteral("auto")),
                 QStringLiteral("Detect automatically"));
        QVERIFY(!checker.languageForWord(QStringLiteral("hello")).isEmpty());
        QVERIFY(!checker.suggestions(misspelled, 5).isEmpty());
        checker.setPreferredLanguage(QStringLiteral("ar"));
        QVERIFY(checker.isCorrect(QStringLiteral("كتاب")));
        checker.setPreferredLanguage(QStringLiteral("auto"));

        QString uniqueSuffix;
        for (const QChar digit : QString::number(QCoreApplication::applicationPid()))
            uniqueSuffix.append(QChar(static_cast<ushort>(0x61 + digit.digitValue())));
        const QString uniqueWord = QStringLiteral("zzqxjv") + uniqueSuffix;
        QVERIFY(!checker.isCorrect(uniqueWord));
        SpellChecker::addPersonalWord(uniqueWord);
        SpellChecker freshChecker;
        QVERIFY(freshChecker.isCorrect(uniqueWord));

        const QString ignoredWord = QStringLiteral("qwertyzz") + uniqueSuffix;
        QVERIFY(!freshChecker.isCorrect(ignoredWord));
        freshChecker.ignoreWord(ignoredWord);
        QVERIFY(freshChecker.isCorrect(ignoredWord));
    }

    void spellPreferencesPersist()
    {
        AppController app;
        app.setSpellCheck(false);
        app.setSpellLanguage(QStringLiteral("fa-IR"));
        AppController reloaded;
        QCOMPARE(reloaded.spellCheck(), false);
        QCOMPARE(reloaded.spellLanguage(), QStringLiteral("fa-IR"));
        reloaded.setSpellCheck(true);
        reloaded.setSpellLanguage(QStringLiteral("auto"));
    }

    void sampleDocumentsAreSpellClean()
    {
        for (const QString &name : { QStringLiteral("welcome-en.md"),
                                     QStringLiteral("welcome-ar.md") }) {
            QFile file(examplePath(name));
            QVERIFY(file.open(QIODevice::ReadOnly));
            QTextDocument document;
            MarkdownHighlighter highlighter(&document);
            document.setPlainText(QString::fromUtf8(file.readAll()));
            highlighter.rehighlight();
            if (highlighter.spellingIssueCount() != 0) {
                // Report where the unexpected flags are for quick diagnosis.
                QStringList flagged;
                for (QTextBlock block = document.begin(); block.isValid(); block = block.next()) {
                    for (const QTextLayout::FormatRange &range : block.layout()->formats()) {
                        if (range.format.boolProperty(QTextFormat::UserProperty + 1))
                            flagged.append(block.text().mid(range.start, range.length));
                    }
                }
                QVERIFY2(false, qPrintable(name + QStringLiteral(": ")
                                           + QString::fromLatin1(
                                               flagged.join(QStringLiteral(",")).toUtf8().toHex())));
            }
        }
    }

    void editHistorySnapshotsAndRestore()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("history.md"));
        {
            QFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write("First line\n");
        }

        DocumentController controller;
        QVERIFY(controller.openFilePath(path));
        QCOMPARE(controller.history().size(), 1);
        const int initialId = controller.history().at(0).toMap().value("id").toInt();

        controller.updateText(QStringLiteral("First line\nSecond line\n"));
        QTRY_VERIFY_WITH_TIMEOUT(controller.history().size() >= 2, 3000);
        const QVariantList history = controller.history();
        QCOMPARE(history.at(0).toMap().value("source").toString(), QStringLiteral("edit"));
        QCOMPARE(history.at(0).toMap().value("added").toInt(), 1);

        QVERIFY(controller.restoreHistoryRevision(initialId));
        QCOMPARE(controller.text(), QStringLiteral("First line\n"));
        QVERIFY(controller.dirty());
        QCOMPARE(controller.history().at(0).toMap().value("source").toString(),
                 QStringLiteral("restore"));
        QVERIFY(controller.history().size() >= 3);

        // File-backed history survives closing and reopening the document.
        DocumentController reopened;
        QVERIFY(reopened.openFilePath(path));
        QVERIFY(reopened.history().size() >= 3);
        QVERIFY(reopened.historyText(initialId) == QStringLiteral("First line\n"));
    }

    void exportPdfFetchesExternalImages()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        QImage stamp(24, 12, QImage::Format_ARGB32);
        stamp.fill(QColor(QStringLiteral("#D4AF37")));
        QByteArray png;
        QBuffer buffer(&png);
        QVERIFY(buffer.open(QIODevice::WriteOnly));
        QVERIFY(stamp.save(&buffer, "PNG"));
        buffer.close();

        QTcpServer server;
        QVERIFY(server.listen(QHostAddress::LocalHost, 0));
        QObject::connect(&server, &QTcpServer::newConnection, &server, [&server, png]() {
            while (QTcpSocket *socket = server.nextPendingConnection()) {
                auto handleRequest = [socket, png]() {
                    const QByteArray request =
                        socket->property("requestBuffer").toByteArray() + socket->readAll();
                    socket->setProperty("requestBuffer", request);
                    if (!request.contains("\r\n\r\n"))
                        return;
                    QByteArray response = "HTTP/1.1 200 OK\r\n"
                                          "Content-Type: image/png\r\n"
                                          "Connection: close\r\n"
                                          "Content-Length: " + QByteArray::number(png.size())
                                          + "\r\n\r\n" + png;
                    socket->write(response);
                    socket->disconnectFromHost();
                };
                QObject::connect(socket, &QTcpSocket::readyRead, socket, handleRequest);
                if (socket->bytesAvailable() > 0)
                    handleRequest();
            }
        });

        const QString markdown = QStringLiteral(
            "# Remote image\n\n"
            "![remote stamp](http://127.0.0.1:%1/stamp.png)\n")
            .arg(server.serverPort());
        const QString outputPath = dir.filePath(QStringLiteral("remote.pdf"));
        DocumentExporter exporter;
        QVERIFY(exporter.exportPdf(markdown,
                                   QUrl::fromLocalFile(dir.path() + QLatin1Char('/')),
                                   QUrl::fromLocalFile(outputPath)));
        QFile file(outputPath);
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QByteArray pdf = file.readAll();
        QVERIFY(pdf.startsWith("%PDF-"));
        QVERIFY(pdf.contains("/Subtype /Image"));

        // An unreachable external image fails gracefully without blocking the
        // rest of the document export.
        const QString brokenPath = dir.filePath(QStringLiteral("broken.pdf"));
        QTcpServer closedServer;
        QVERIFY(closedServer.listen(QHostAddress::LocalHost, 0));
        const quint16 closedPort = closedServer.serverPort();
        closedServer.close();
        const QString brokenMarkdown = QStringLiteral(
            "# Missing image\n\n"
            "![missing](http://127.0.0.1:%1/missing.png)\n\n"
            "The rest of the document still exports.\n").arg(closedPort);
        QVERIFY(exporter.exportPdf(brokenMarkdown,
                                   QUrl::fromLocalFile(dir.path() + QLatin1Char('/')),
                                   QUrl::fromLocalFile(brokenPath)));
        QFile brokenFile(brokenPath);
        QVERIFY(brokenFile.open(QIODevice::ReadOnly));
        QVERIFY(brokenFile.readAll().startsWith("%PDF-"));
    }
};

QTEST_MAIN(MarkdownTests)
#include "tst_markdown.moc"
