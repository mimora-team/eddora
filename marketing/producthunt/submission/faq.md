# Eddora FAQ

Ready-to-use answers for Product Hunt comments, the maker comment, Reddit threads and support replies. Every answer is based on the v1.6.0 audit in [`../research/product-audit.md`](../research/product-audit.md).

> **Licence status and release gate:** the repository now licenses Eddora application code under **GPL-3.0-or-later** (`LICENSE`) with brand assets covered separately by `TRADEMARK.md`. The already-published v1.6.0 binaries predate this change - publish the next tagged release (e.g. v1.7.0) before using the open-source answers below publicly.

---

## Product basics

### What is Eddora?

Eddora is a calm desktop Markdown editor for Windows, macOS and Linux. It shows Markdown source beside a live rendered preview and is designed from the start for right-to-left and left-to-right writing. It is free to download and works completely offline — no account and no telemetry.

### Is Eddora free?

Yes. The v1.6.0 downloads are free: Windows installer, macOS DMGs (Apple silicon and Intel), Linux Flatpak bundle and AppImage. There is no paid tier, account or subscription.

### Is Eddora open source?

Yes - Eddora's application code is free software under the **GNU General Public License, version 3 or later** (`GPL-3.0-or-later`). The source is on GitHub at https://github.com/mimora-team/eddora; issues, Discussions and pull requests are welcome. The Eddora name, logo and visual identity are Mimora Team brand assets covered separately by [`TRADEMARK.md`](https://github.com/mimora-team/eddora/blob/main/TRADEMARK.md), not by the GPL.

**Release timing:** v1.6.0 predates the licence change; the next tagged release from the GPL branch (for example v1.7.0) carries GPL-3.0-or-later. Do not describe the existing v1.6.0 binaries as GPL-licensed.

### What platforms are supported?

v1.6.0 ships for:

- **Windows 10/11 (x64):** `Eddora-1.6.0-windows-x64-setup.exe`
- **macOS Apple silicon:** `Eddora-1.6.0-macos-arm64.dmg`
- **macOS Intel:** `Eddora-1.6.0-macos-x64.dmg`
- **Linux x86_64:** `Eddora-1.6.0-linux-x86_64.flatpak` (recommended) or `Eddora-1.6.0-linux-x86_64.AppImage`

There are no mobile apps, Windows ARM builds or Linux ARM builds in v1.6.0. Download from https://eddora.mimora.dev/ or https://github.com/mimora-team/eddora/releases/latest.

### Is there a web version or an account?

No account is required, and there is no hosted web app. Eddora is a desktop application that opens and saves local Markdown files.

### What is new in v1.6.0?

v1.6.0 adds community links in the title-bar menu and About dialog for GitHub Discussions, bug reports and feature requests, plus a **Copy diagnostics** action that copies version, OS, architecture, Qt, theme, view mode and editor direction without document content or file paths. It also introduces the refreshed board-faithful Eddora app icon and updated icon, screenshot and social assets, while retaining the multi-tab sessions, list continuation, clickable checklists and offline Mermaid diagrams introduced in 1.5.0. The next release from the current development branch adds GPL-3.0-or-later licensing and a separate brand policy. Full list: https://github.com/mimora-team/eddora/blob/main/CHANGELOG.md

---

## Writing, RTL and LTR

### How does RTL/LTR support work?

- **Preview:** automatic and per block. Each heading, paragraph, list item, blockquote, table and diagram picks RTL or LTR from its first strong directional letter. RTL/LTR blocks can coexist in one document, and each aligns naturally. The preview cannot be manually switched.
- **Editor pane:** manual control. A clickable pill in the editor header shows RTL or LTR; `Ctrl+Shift+X` cycles the active pane’s direction. The preference is remembered.
- **Interface:** menus, toolbar, dialogs, placeholders and other chrome stay in English and fixed LTR; only the document panes follow RTL.
- **Code:** fenced and inline code stay left-to-right and left-aligned in both panes, even inside RTL text or when the code contains Arabic comments.

### Does Eddora support Arabic and Persian?

Yes. Arabic is the reference RTL language in the examples and docs, and Vazirmatn is bundled for Arabic/Persian prose. The application UI is English-only, but you can write documents in Arabic, Persian, Hebrew or any RTL script; example files `welcome-ar.md` and `welcome-en.md` are installed beside the executable (or available in `resources/samples/`). Reports and questions in Arabic or Persian are welcome in GitHub Discussions; maintainers may reply in English.

### Are Arabic and English mixed in one document?

Yes. Direction is decided per block, so an Arabic heading or paragraph can sit above an English paragraph, list or code block in the same preview. In the editor, you can switch the pane direction at any time.

### Can I change the font or use my own fonts?

Not currently. Eddora bundles three typefaces: **Vazirmatn** for UI and Arabic/Persian prose, **Cormorant Garamond** for the wordmark and LTR display headings, and **JetBrains Mono** for code. You can zoom text from 11 to 24 px (`Ctrl+=`, `Ctrl+-`, `Ctrl+0`), but there is no font picker or custom CSS editor in v1.6.0. All bundled fonts work offline.

### What Markdown features are supported?

Headings, paragraphs, bold/italic/strikethrough, inline code, links (safe schemes only), nested blockquotes, ordered/unordered/task lists, horizontal rules, GFM pipe tables, standalone images, fenced/indented code blocks with syntax highlighting and copy, and fenced `mermaid` diagrams (flowcharts, sequence, state, class, ER, XY charts and other supported types). Raw HTML in Markdown is escaped.

### What is not supported?

Not in v1.6.0: LaTeX/math equations, footnotes, wikilinks/backlinks, a vault/file-tree sidebar, plugins or a theme editor, cloud sync, collaboration, mobile apps, AI writing features. Eddora is a focused editor, not a PKM suite or publication workbench.

---

## Diagrams, export and files

### How do Mermaid diagrams work offline?

Fenced ```` ```mermaid ```` blocks render to inline SVG using a bundled JavaScript renderer on Qt’s engine — no browser, WebView, CDN or network. Diagrams stay in their own left-to-right card with a copy-source button. Invalid or unsupported diagrams keep the source visible with a clear error instead of breaking the document. Diagrams are included in HTML and PDF exports.

### What can I export?

- **Self-contained HTML:** one file with inline Nordic paper styling, embedded Mermaid SVG and local images embedded as base64 data URIs.
- **A4 PDF:** bundled fonts, per-block RTL/LTR direction, Arabic shaping, syntax-highlighted code blocks, diagrams and resolved local images.

Shortcuts: `Ctrl+Shift+H` (HTML), `Ctrl+Shift+P` (PDF); both also appear in the title-bar menu.

### Where are the example documents?

Packaging installs `welcome-ar.md` and `welcome-en.md` into an `examples/` folder beside the executable. Fresh launches open a blank tab, not an example. For local development builds, copy `resources/samples` to `build/examples` and use `--sample ar` or `--sample en`. The sample files are also in `resources/samples/` in the repository.

### Does Eddora sync my documents or have mobile apps?

No. Files stay local on your computer; there is no Eddora account, cloud sync or mobile companion. You can of course keep your Markdown files in any folder you already sync yourself.

### Does Eddora collect telemetry?

No. The website states no telemetry, and Eddora includes no analytics, accounts or background network service. A document that references a remote `http(s)` image may make the preview request that image URL; local images work fully offline. Clicking an external link hands it to your default browser. (This is why launch success measurement uses GitHub downloads, Product Hunt and opt-in feedback — not in-app tracking.)

---

## Installation and troubleshooting

### Why do Windows SmartScreen or macOS Gatekeeper warn me?

The Windows installer and macOS DMGs are not commercially code-signed/notarized yet. macOS builds are ad-hoc signed, not notarized; Windows may show a SmartScreen confirmation. The files are official GitHub release assets. If you prefer a smoother Linux install, use the Flatpak bundle:

`flatpak install --user ./Eddora-1.x.x-linux-x86_64.flatpak`

If a warning blocks installation, tell us your OS/version in GitHub Discussions and we’ll help.

### Which download should I pick on a Mac?

Apple silicon (M1/M2/M3/M4 and later): `Eddora-1.6.0-macos-arm64.dmg`. Intel Mac: `Eddora-1.6.0-macos-x64.dmg`. Drag Eddora into Applications. There is no universal DMG in v1.6.0.

### Does the Flatpak / AppImage work on my Linux distribution?

The release targets Linux x86_64. The Flatpak bundle is recommended and installs per user with `flatpak install --user ./Eddora-*-linux-x86_64.flatpak`. The AppImage can be made executable (`chmod +x`) and run directly. ARM Linux is not buildable from the current release assets.

### Is there a keyboard shortcuts reference?

Yes. Open the title-bar menu → **Keyboard shortcuts**, or press `F1` / `Ctrl+/`. It groups document, view, heading and formatting shortcuts.

---

## Feedback, bugs and Mimora

### Where do I report a bug, request a feature or ask a question?

- **Questions / workflows / general chat:** https://github.com/mimora-team/eddora/discussions
- **Ideas / feature requests:** https://github.com/mimora-team/eddora/discussions/categories/ideas or the [feature request form](https://github.com/mimora-team/eddora/issues/new?template=feature_request.yml)
- **Bug reports:** [bug report form](https://github.com/mimora-team/eddora/issues/new?template=bug_report.yml)
- **Security vulnerabilities:** privately via https://github.com/mimora-team/eddora/security/advisories/new — never in a public issue or Discussion. See [`SECURITY.md`](https://github.com/mimora-team/eddora/blob/main/SECURITY.md).
- **Support guide:** [`SUPPORT.md`](https://github.com/mimora-team/eddora/blob/main/SUPPORT.md)

Eddora is maintained on a best-effort basis; no SLA is guaranteed. Include the Eddora version (title-bar menu → **About Eddora**), your OS/desktop, and minimal reproduction steps. Do not paste private documents, file paths or credentials.

### Who makes Eddora, and how is it related to Mimora?

Eddora is designed and maintained by **Mimora Team**, an independent software engineering studio (https://mimora.dev). Eddora is its own product brand; Mimora is the maker behind it. “A product of Mimora Team.” On GitHub: https://github.com/mimora-team · X: https://x.com/MimoraDev.
