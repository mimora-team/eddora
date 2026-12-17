#pragma once

#include <QObject>
#include <QVariantList>
#include <QVariantMap>

// Parses Markdown into a list of block maps that the QML preview renders.
// Inline markup is converted to a conservative subset of rich-text HTML,
// with colors provided by the QML theme.
class MarkdownParser : public QObject
{
    Q_OBJECT

public:
    explicit MarkdownParser(QObject *parent = nullptr);

    // options: { "rtl": bool, "baseUrl": url }
    Q_INVOKABLE QVariantList parse(const QString &markdown,
                                   const QVariantMap &palette,
                                   const QVariantMap &options = QVariantMap()) const;

    // Returns syntax-highlighted rich-text HTML for a code block.
    Q_INVOKABLE QString highlightCode(const QString &code,
                                      const QString &language,
                                      const QVariantMap &palette) const;
};
