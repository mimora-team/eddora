#pragma once

#include <QString>
#include <QVariantMap>

// Renders ```` ```mermaid ```` diagrams to self-contained SVG using the bundled
// beautiful-mermaid/ELK JavaScript bundle on Qt's QJSEngine. No browser or
// network access is required.
struct MermaidRenderResult
{
    QString svg;
    QString error;
    qreal width = 0;
    qreal height = 0;
};

class MermaidRenderer
{
public:
    static MermaidRenderResult render(const QString &code, const QVariantMap &palette);
};
