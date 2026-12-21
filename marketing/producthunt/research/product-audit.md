# Product and launch-readiness audit

**Snapshot date:** 2026-12-20 (UTC)
**Launch baseline:** Eddora **v1.7.0**, planned GPL-3.0-or-later release on **2027-01-05** (confirm tag/assets before scheduling). The current public release **v1.6.0** (2026-12-20) predates the licence change and must not be described as open source.
**Audited from:** `README.md`, `CHANGELOG.md`, `LICENSE`, `CMakeLists.txt`, `qml/Theme.qml`, `src/`, `docs/screenshots/`, `site/`, `.github/`, the tagged v1.7.0 release, GitHub API metadata and the live website.

This file is the fact base for every other document in `marketing/producthunt/`. If a later edit adds a product claim that is not in this audit, stop and verify it in the repository first.

---

## 1. Decisions needed before publishing the launch

These are launch gates, not marketing suggestions.

| # | Gate | What the repository says | What the package does | Action required |
| :-- | :--- | :--- | :--- | :--- |
| 1 | **Open source — GPL-3.0-or-later applied, release gate pending** | The working branch replaces `LICENSE` with the GNU GPL v3.0 or later, adds `TRADEMARK.md` for the Eddora brand assets, updates README, website, About dialog, installer/AppStream metadata, release workflow and Product Hunt copy. The currently published v1.6.0 binaries predate the change and remain under the earlier terms until the v1.7.0 release ships on 5 January 2027. | Primary copy now presents Eddora as free and open source under **GPL-3.0-or-later**, with brand assets kept separate under `TRADEMARK.md`. The old conditional phrasing is retired. | Publish **v1.7.0** on **5 January 2027** before scheduling or announcing the open-source copy. Then confirm GitHub licence detection, site footer, installer/AppStream metadata and downloadable assets all show GPL-3.0-or-later. Never describe the older v1.6.0 binaries as GPL-licensed. |
| 2 | **Latest release is v1.7.0, not v1.3.0** | `CMakeLists.txt` is 1.7.0; tag `v1.7.0` exists; GitHub `/releases/latest` resolves to v1.7.0; the live website shows v1.7.0. v1.3.0 was published 2026-12-18. | Every link uses `/releases/latest` or the v1.7.0 release. Feature list matches v1.7.0. | Use v1.7.0 in the Product Hunt page and posts. Treat the brief’s v1.3.0 link as stale. |
| 3 | **Community links and diagnostics are released in v1.7.0 (resolved)** | The `feature/community-links` work (`14abd6b`, `2b067dd`, `fc3c012`, `22fdf26`) was merged into `dev`/`main` and is included in v1.7.0. The title-bar menu and About dialog link to Discussions, bug reports and feature requests and include **Copy diagnostics**. `docs/screenshots/dark-menu-rtl.png` and `light-about.png` were refreshed from the v1.7.0 build (with recent files cleared for the menu capture). | Product Hunt copy may mention in-app community links and Copy diagnostics; the seven-card gallery remains focused on the writing workspace and does not use the menu/About captures. | None; keep the refreshed v1.7.0 screenshots as the source of truth. |
| 4 | **Typography claims verified (resolved)** | Fonts are fixed in `qml/Theme.qml`: Vazirmatn (UI + prose), Cormorant Garamond (wordmark + LTR display headings), JetBrains Mono (code), with 11–24 px text zoom (default 15) and no font picker/user CSS/theme loader. | Copy says “bundled typography” / “bundled fonts” and notes the 11–24 px zoom, never “custom typography”, “custom fonts”, “font picker” or “bring your own font”. | Keep the claim as “bundled typography”; add a real font picker only if that becomes a product decision later. |
| 5 | **Installers are unsigned / not notarized** | Windows installer and macOS DMGs are not code-signed; macOS builds are ad-hoc signed. Windows SmartScreen or Gatekeeper may warn. Linux Flatpak is the recommended path. | FAQ, maker comment and launch checklist address the warnings plainly. | Optional: sign/notarize before paid promotion. Otherwise make install notes easy to find and never dismiss the warning as “nothing to worry about”. |
| 6 | **No website analytics** | `site/` contains no analytics or tag manager script. GitHub traffic API is private (401 without auth) and only the repository owner can see it in Insights → Traffic. | Success metrics rely on Product Hunt dashboard, GitHub release download counts, GitHub Insights (owner), X analytics and opt-in feedback. Website visits are flagged as not measurable without a separate approved analytics change. | If website traffic is a required KPI, add privacy-friendly analytics to `site/` as a separate approved change before launch. Do not add app telemetry; “no telemetry” is a product promise. |
| 7 | **Platform scope is desktop x64/arm64, not every device** | v1.7.0 assets: Windows x64 installer; macOS arm64 and x64 DMG; Linux x86_64 Flatpak and AppImage. No mobile apps, no Linux ARM build, no Windows ARM build in the release. | Copy names the exact platforms. “Every desktop” is used only as a brand phrase if at all; the concrete list is always close by. | Keep the platform table handy for comments and Reddit replies. |
| 8 | **Brand icon aligned with the branding board (resolved)** | The branding board shows a classic serif E with a tucked white quill on deep blue (APP ICON (DARK)) and an ivory-background light variant. The previous bundled icon used a Cormorant-style E with a long gold-lined quill. | All icon references were updated across the repository: board-faithful vector masters in `resources/icons/eddora-icon-dark.svg` and `eddora-icon-light.svg` (mirrored under `site/assets/icons/`), regenerated PNG/ICO/ICNS rasters, favicons, the Linux launcher PNG, `site/assets/og-image.png`, curated screenshots, WebP site copies, landing previews and the Product Hunt gallery visuals. | None for launch. The SVG masters now carry the board-faithful mark; keep future edits sourced from the branding board and regenerate all derived assets. |

---

## 2. Verified product facts

### Identity and maker

| Field | Verified value | Source |
| :--- | :--- | :--- |
| Product name | **Eddora** | `README.md`, `CMakeLists.txt` |
| Brand promise | `WRITE • ORGANIZE • EXPLORE` | `README.md`, branding board |
| Brand tagline | **Write your own saga.** | `site/index.html` |
| What it is | A calm desktop Markdown editor built with Qt 6 and QML, shaped by Nordic clarity | `README.md`, `CMakeLists.txt` |
| Parent / maker | **Mimora Team** (“Mimora”), independent software engineering studio, https://mimora.dev | `README.md`, `LICENSE`, https://mimora.dev |
| Maker contact | `hello@mimora.dev` | https://mimora.dev |
| Public maker profile | GitHub [@ramajd](https://github.com/ramajd) (Reza Alizadeh Majd); X [@r_amajd](https://x.com/r_amajd) | GitHub API, public profile |
| Studio X / GitHub | [@MimoraDev](https://x.com/MimoraDev); https://github.com/mimora-team | https://mimora.dev, GitHub org API |
| Copyright / licence | © 2026 Mimora Team. Application code: **GPL-3.0-or-later** (`LICENSE`). Brand assets: all rights reserved under `TRADEMARK.md`. | `LICENSE`, `TRADEMARK.md`, README, installers, website |
| Official website | https://eddora.mimora.dev/ | `site/`, live site |

### Release and distribution (v1.7.0)

| Platform | Asset in v1.7.0 | Notes |
| :--- | :--- | :--- |
| Windows 10/11 (x64) | `Eddora-1.7.0-windows-x64-setup.exe` | Inno Setup installer, Start Menu shortcuts, optional desktop shortcut, bundled Qt runtime and `examples/`. Not code-signed. |
| macOS (Apple silicon) | `Eddora-1.7.0-macos-arm64.dmg` | Drag to Applications. Ad-hoc signed, not notarized. |
| macOS (Intel) | `Eddora-1.7.0-macos-x64.dmg` | Drag to Applications. Ad-hoc signed, not notarized. |
| Linux (x86_64) | `Eddora-1.7.0-linux-x86_64.flatpak` | Recommended Linux option: `flatpak install --user ./Eddora-*.flatpak`. |
| Linux (x86_64) | `Eddora-1.7.0-linux-x86_64.AppImage` | `chmod +x` and run. |
| Checksums | `SHA256SUMS.txt` | Published with release. |

Release page: https://github.com/mimora-team/eddora/releases/tag/v1.7.0 (latest: https://github.com/mimora-team/eddora/releases/latest). Example documents are installed in `examples/` beside the executable, not compiled into the binary; `--sample ar|en` loads them when present. Fresh launches open a blank tab; previous sessions restore.

### Verified capabilities

**Editing and workspace**

- Markdown source editor with live Markdown styling in Write and Split modes: heading hierarchy, bold/italic/strikethrough, inline code, links, dark code cards while Markdown markers stay visible.
- Live rendered preview with headings, paragraphs, emphasis, strikethrough, inline code, links, nested block quotes, ordered/unordered/task lists, horizontal rules, GFM pipe tables, standalone images, fenced/indented code blocks and Mermaid diagrams.
- Formatting toolbar: bold, italic, strikethrough, inline code, code block, quote, H1–H4, bulleted/numbered/task lists, link, insert table, undo, redo.
- Enter continues bullet, numbered and task list items at the same indentation (numbered increments, tasks start unchecked); Enter on an empty list item removes the marker.
- Task checkboxes in the preview are clickable and toggle the matching `- [ ]` / `- [x]` marker in the source.
- Multi-tab editing: each tab keeps its own text, path, dirty state and direction; `Ctrl+N`, `Ctrl+O`, `Ctrl+W`, `Ctrl+Tab`/`Ctrl+Shift+Tab`; opening an already-open file focuses its tab; recents; drag-and-drop; save / save as; unsaved-changes guard walks through every dirty tab before closing.
- Session restore: open tabs (including unsaved drafts) and active tab restore at next launch; clean file tabs reload from disk. Skipped in `--sample`/screenshot runs.
- Reading mode hides and unfocuses the editor and makes it read-only.
- Adjustable editor/preview splitter, line-wrap toggle, text zoom (11–24 px, default 15; persisted), scroll-sync toggle in both pane headers with proportional synchronized scrolling (persisted), window size and maximized state persisted.
- Frameless window with custom caption buttons on the physical top-right; keyboard shortcuts reference (`F1` / `Ctrl+/`).
- Status bar: line/column, word count, character count.

**Bidirectional (RTL/LTR) writing**

- Editor pane direction control in the editor header: a clickable pill toggles **RTL / LTR**; `Ctrl+Shift+X` cycles direction; the preference is persisted (`auto`, `rtl`, `ltr`). In `auto`, direction follows document detection.
- Preview direction is **automatic and per block**: each heading, paragraph, list item, blockquote, table and Mermaid block gets an `rtl` flag from its first strong directional letter. There is no manual preview direction toggle.
- Mixed-direction documents work in one preview: RTL and LTR blocks choose alignment independently.
- Window chrome, toolbar, menus, dialogs, empty states, tooltips, UI text and formatting placeholders stay fixed English/LTR.
- Code blocks and inline code rendering in the preview are forced LTR and left-aligned, with an explicit LTR mark, even inside RTL documents and even when code contains Arabic comments/strings. The editor applies LTR block formats to fenced code lines.
- Arabic is the reference RTL language in examples, docs and screenshots. Vazirmatn (Regular–ExtraBold) is bundled and used for UI and RTL/Arabic prose.
- Example documents: `examples/welcome-ar.md` (Arabic) and `examples/welcome-en.md` (English), installed beside the executable; Arabic UI text is user content, while the application UI stays English.

**Diagrams and code**

- Fenced ```` ```mermaid ```` blocks render offline to inline SVG via bundled `beautiful-mermaid` + `elkjs` JavaScript on Qt’s `QJSEngine` — no browser, WebView, CDN or network.
- Supported diagram types documented: flowcharts, sequence diagrams, state diagrams, class diagrams, ER diagrams and XY charts; Arabic labels work in RTL documents. Diagrams stay in their own LTR card with a copy-source action. Invalid/unsupported diagrams keep source visible with an error message.
- Mermaid diagrams embed in HTML and PDF exports.
- Code syntax highlighting covers QML, C-family, Python, JavaScript/TypeScript, JSON, YAML, Bash, SQL, HTML/XML, CSS and more; language label and click-to-copy in preview code cards.

**Export**

- Self-contained HTML export: inline paper styling, inline Mermaid SVG, local images embedded as base64 data URIs; one file.
- A4 PDF export via `QTextDocument`/`QPdfWriter`: bundled fonts, per-block RTL/LTR direction, Arabic shaping, syntax-highlighted code blocks, Mermaid diagrams and resolved local images.
- Shortcuts: `Ctrl+Shift+H` (HTML), `Ctrl+Shift+P` (PDF). Local image references without extension are probed for common image suffixes.

**Themes, typography and privacy**

- Two complete hand-tuned themes, persisted: **Dark “Nordic night”** (deep Nordic-blue surfaces, ivory text, rune-gold accents) and **Light “Nordic daylight”** (warm ivory surfaces, Nordic-blue ink). The preview is always an ivory-paper sheet with its own tokens.
- Code blocks use dark Nordic navy in both themes with light syntax colors.
- Bundled fonts: **Vazirmatn** (UI/prose/Arabic/Persian), **Cormorant Garamond** (wordmark and LTR display headings), **JetBrains Mono** (code). Fonts, icons, logos and the diagram renderer are compiled into the app; fonts work offline.
- No account required, no telemetry, and no connection needed to write. Fonts, icons, examples, themes and the Mermaid renderer are bundled; clicking an external link opens it in the system browser. A document that references a remote `http(s)` image can make the preview request that image URL, while local images work fully offline. Eddora has no telemetry or background network service. Raw HTML in Markdown is escaped; link schemes are allow-listed (`http`, `https`, `mailto`, `ftp`, `ftps`, `tel`).
- Everything is offline-first; Mermaid, fonts, icons and examples travel with the installer.

**Community and diagnostics (v1.7.0)**

- Title-bar menu and About dialog include **Discussions**, **Report a bug**, **Request a feature** and **Copy diagnostics** links/actions.
- **Copy diagnostics** copies version, OS, architecture, Qt, theme, view mode and editor direction — no document content, file paths, recent files or hostnames. The current version shown in the app is 1.7.0.
- GitHub Discussions, issue forms ([bug report](https://github.com/mimora-team/eddora/issues/new?template=bug_report.yml), [feature request](https://github.com/mimora-team/eddora/issues/new?template=feature_request.yml)), `SUPPORT.md` and `SECURITY.md` are live; the landing-page footer links to Discussions, bug reports, feature requests and License (GPL-3.0).
- **Open-source licence (v1.7.0, planned 5 January 2027):** repository `LICENSE` is GNU GPL v3.0 or later; `TRADEMARK.md` keeps the Eddora name, logo, icons and visual identity as Mimora Team brand assets. The About dialog notes that Eddora is free software under the GNU GPL v3.0 or later; website footer and metadata carry the GPL note. Publish v1.7.0 and verify it before using GPL/open-source claims publicly; the currently published v1.6.0 binaries predate this change.

**Not present in v1.7.0 (do not imply otherwise)**

- No plugin API or plugin marketplace; no vault/backlink graph/Zettelkasten system; no cloud sync, accounts, collaboration or mobile apps; no LaTeX/math rendering; no footnotes/wikilinks/front-matter UI; no user-installed fonts, custom CSS or theme editor; no AI writing features; no auto-update mechanism is documented; no Linux ARM or Windows ARM builds.

### Community and repository state

- GitHub repository: https://github.com/mimora-team/eddora (public).
- Discussions enabled: https://github.com/mimora-team/eddora/discussions; pinned “Welcome to Eddora - start here” announcement: https://github.com/mimora-team/eddora/discussions/1.
- Issue forms live on `main`: bug report (`?template=bug_report.yml`), feature request (`?template=feature_request.yml`), plus `SUPPORT.md` and `SECURITY.md` (private advisory reporting).
- One public contributor in GitHub API (`ramajd`), 2 public org repos (`eddora`, `website`).
- Repository topics are currently empty (`topics: []`). Adding topics is a manual launch-prep task.

### Baseline metrics (2026-12-20 ~12:00 UTC)

| Metric | Baseline | How measured |
| :--- | :--- | :--- |
| GitHub stars / forks / watchers / open issues | 0 / 0 / 0 / 0 | GitHub API |
| v1.7.0 asset downloads (all assets) | Record after the v1.7.0 release publishes; prior v1.5.0 snapshot was 7 total (6 app assets + SHA256SUMS) | GitHub API release assets |
| Website sessions / referrals | Not measurable yet | No analytics installed in `site/` |
| Product Hunt listing | None referenced in repo; verify on Product Hunt before submitting | Repo + manual check |
| X follower / engagement baseline | Not verified; check @MimoraDev and @r_amajd analytics | X dashboard |

Treat these baselines as **starting from near zero**. Targets in `launch/success-metrics.md` are deliberately modest and focus on learning, downloads and conversations, not a top leaderboard finish.

---

## 3. Copy rules: use and avoid

### Use only these verified claims

- “A calm desktop Markdown editor for Windows, macOS, and Linux.”
- “Free to download” (the v1.7.0 release assets are publicly downloadable at no charge).
- “Live preview” / “split view” / “write and read side by side”.
- “First-class RTL and LTR support”; “the editor pane can switch between RTL and LTR”; “the preview detects direction per block automatically”.
- “Code blocks stay left-to-right, even in RTL documents.”
- “Offline Mermaid diagrams.”
- “Multi-tab editing with restored sessions, including unsaved drafts” (v1.7.0).
- “Smart list continuation and clickable task checklists.”
- “Export to self-contained HTML or A4 PDF.”
- “Light and dark themes, with bundled Vazirmatn, Cormorant Garamond and JetBrains Mono.”
- “No account, no telemetry, works offline.”
- “A product of Mimora Team” / “made by Mimora Team, an independent software studio.”
- “Free and open source under GPL-3.0-or-later” (application code; publish the GPL-licensed release first and keep the brand-asset carve-out clear).
- “The Eddora name, logo and visual identity are Mimora Team brand assets covered by a separate trademark policy.”
- “Source code, issues and Discussions are on GitHub.”

### Avoid these claims

- Claiming the brand assets are GPL-licensed; the GPL covers application code, while `TRADEMARK.md` covers the marks.
- Saying “MIT”, “Apache”, “public domain” or “unlicensed” — the code licence is GPL-3.0-or-later.
- Describing the currently published v1.6.0 binaries as GPL-licensed before v1.7.0 ships.
- “Custom fonts”, “font picker”, “bring your own fonts”, “custom themes/CSS”.
- “Replaces Obsidian / Typora / Notion / Word”, “best”, “fastest”, “lightest”, “most powerful”.
- “Full CommonMark/GFM compliant” (say “supports the Markdown elements listed here” instead).
- LaTeX/math, footnotes, wikilinks, backlinks, graph view, plugins, sync, collaboration, web clipper, mobile apps, AI features, auto-update.
- “Every platform” without naming the actual four release targets; no Windows ARM, Linux ARM, Android or iOS.
- “No install warnings” (Windows SmartScreen and macOS Gatekeeper may prompt).
- “Free forever” or specific future pricing promises.
- Qt/QML as the headline benefit. Mention it only in technical or maker-story contexts; do not lead with implementation details.

---

## 4. Source index

Local sources:
[`README.md`](../../../README.md) · [`CHANGELOG.md`](../../../CHANGELOG.md) · [`LICENSE`](../../../LICENSE) · [`TRADEMARK.md`](../../../TRADEMARK.md) · [`CMakeLists.txt`](../../../CMakeLists.txt) · [`qml/Theme.qml`](../../../qml/Theme.qml) · [`site/index.html`](../../../site/index.html) · [`site/assets/js/site.js`](../../../site/assets/js/site.js) · [`resources/samples/welcome-ar.md`](../../../resources/samples/welcome-ar.md) · [`resources/samples/welcome-en.md`](../../../resources/samples/welcome-en.md) · [`SUPPORT.md`](../../../SUPPORT.md) · [`SECURITY.md`](../../../SECURITY.md) · [`.github/COMMUNITY_WELCOME.md`](../../../.github/COMMUNITY_WELCOME.md)

External:
[GitHub repository](https://github.com/mimora-team/eddora) · [v1.7.0 release](https://github.com/mimora-team/eddora/releases/tag/v1.7.0) · [GitHub Discussions](https://github.com/mimora-team/eddora/discussions) · [Eddora website](https://eddora.mimora.dev/) · [Mimora](https://mimora.dev/) · [Mimora Team on GitHub](https://github.com/mimora-team)
