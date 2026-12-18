#pragma once

#include <QByteArray>
#include <QObject>
#include <QString>
#include <QUrl>
#include <QVariantMap>

// Builds standalone HTML documents and PDF exports from Markdown source.
class DocumentExporter : public QObject
{
    Q_OBJECT

public:
    explicit DocumentExporter(QObject *parent = nullptr);

    Q_INVOKABLE QString htmlDocument(const QString &markdown,
                                     const QUrl &baseUrl = QUrl(),
                                     const QVariantMap &palette = QVariantMap(),
                                     const QString &title = QString()) const;

    Q_INVOKABLE bool exportHtml(const QString &markdown,
                                const QUrl &baseUrl,
                                const QUrl &targetUrl,
                                const QVariantMap &palette = QVariantMap());

    Q_INVOKABLE bool exportPdf(const QString &markdown,
                               const QUrl &baseUrl,
                               const QUrl &targetUrl,
                               const QVariantMap &palette = QVariantMap());

signals:
    void errorOccurred(const QString &message);

private:
    QByteArray pdfBytes(const QString &markdown,
                        const QUrl &baseUrl,
                        const QVariantMap &palette,
                        const QString &title) const;
};
