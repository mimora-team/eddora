# Bundled Mermaid renderer

Eddora renders ```` ```mermaid ```` diagrams offline with a self-contained
JavaScript bundle evaluated by Qt's QJSEngine (`src/mermaidrenderer.cpp`).

## Sources

- `beautiful-mermaid` 1.1.3 (MIT, Copyright (c) 2026 Craft Docs)
  https://github.com/lukilabs/beautiful-mermaid
- `elkjs` 0.11.1 (EPL-2.0, Copyright (c) Kieler Eclipse Layout Kernel project)
  https://github.com/kieler/elkjs
- `entities` 7.0.1 (BSD-2-Clause, Copyright (c) Felix Böhm)
  https://github.com/fb55/entities

License texts are kept beside the bundle as `beautiful-mermaid.LICENSE.txt`,
`elkjs.LICENSE.md` and `entities.LICENSE.txt`.

## Bundle generation

The bundle was produced with `esbuild` (bundle, IIFE, minified, target ES2017)
from an entry point that exposes `MermaidRender.renderMermaidSVG`. Because
QJSEngine implements ES2017 rather than newer browser globals and regex
features, the generated bundle includes three compatibility adjustments:

- A prelude defines `atob`, timer stubs and a `__root__`/`window` alias so the
  ELK worker bootstrap and SVG rendering run synchronously without a DOM.
- Two ES2018 regex features in `beautiful-mermaid` are lowered: Unicode `\p{L}`
  and emoji property escapes become explicit character ranges, and the italic
  Markdown regex avoids a lookbehind (`(?<!*)`) that V4 does not support.
- `globalThis` is rewritten to the alias installed by the C++ caller.

`MermaidRenderer::render` then strips the generated `<style>` block, replaces
CSS custom properties and `color-mix()` values with concrete Eddora paper
colors, and expands `<marker>` arrowheads into explicit rotated SVG shapes so
the output renders identically in Qt's SVG engine, the preview, and the
HTML/PDF exporters.

To rebuild, install the pinned packages above, add the QJSEngine prelude from
the list, bundle with the patches described here, and replace
`mermaid-renderer.js`.
