# Eddora

**WRITE • ORGANIZE • EXPLORE**

Eddora is a calm desktop Markdown editor built with **Qt 6 and QML**, shaped by Nordic clarity: deep Nordic-blue surfaces, an ivory-paper preview and restrained rune-gold details. It is designed from the start for right-to-left writing, using **Arabic** as the reference RTL language.

Eddora pairs a focused source editor with a live rendered preview, bundles **Vazirmatn** for Arabic/Persian prose, **Cormorant Garamond** for the wordmark and LTR display headings, and **JetBrains Mono** for code. The editor pane supports manual RTL/LTR direction, the preview follows the document automatically, and code blocks always stay left-to-right.

![Eddora in dark mode, editing an Arabic document](docs/screenshots/dark-rtl.png)

*Nordic dark theme, Arabic RTL document, split view. The editor and preview panes support right-to-left text while code blocks stay left-to-right.*

## Brand identity

The visual source of truth is [`docs/Eddora Nordic App Branding Board.png`](docs/Eddora%20Nordic%20App%20Branding%20Board.png).

| Token | Value | Role |
| :--- | :--- | :--- |
| Nordic Blue | `#0B2D4B` | Primary ink, dark chrome, light-theme actions |
| Fjord Blue | `#4A7CA6` | Secondary blue, links, cool highlights |
| Ivory Cream | `#F7F6F1` | Preview paper, light surfaces, text on navy |
| Stone Gray | `#6B7280` | Muted text and borders |
| Rune Gold | `#D4AF37` | Rules, ornaments, active details and dark-theme emphasis |

- **Logo:** a serif **E** crossed by a quill inside a rounded square, with dark, light and drawn-from-SVG window variants.
- **Dark theme (Nordic night):** deep Nordic-blue window, chrome and editor, ivory text, gold accents and a light ivory-paper preview.
- **Light theme:** ivory-cream surfaces, Nordic-blue actions, fjord-blue secondary details and rune-gold accents.
- **Code blocks:** dark Nordic navy in both themes with light syntax colors, a language label and a one-click **Copy** action.

## Highlights

- **Free and open source**
  - Eddora's application code is free software under the **GNU General Public License, version 3 or later** (`GPL-3.0-or-later`). See [`LICENSE`](LICENSE). The Eddora name, logo and visual identity are Mimora Team brand assets covered by [`TRADEMARK.md`](TRADEMARK.md).
- **First-class RTL support**
  - A clickable **RTL** / **LTR** pill in the editor header switches only the editor pane direction without changing the rest of the application. The preview always follows the document's automatically detected direction and is not manually overridable.
  - Preview direction is detected per block/paragraph from its first strong directional letter, so an Arabic heading or paragraph can render right-to-left next to an English paragraph or list item in the same document. Lists, quotes, and tables follow their own detected direction while code blocks stay left-to-right.
  - RTL editor paragraphs are right-aligned and LTR editor paragraphs are left-aligned; `EditorBridge` applies the chosen base direction and alignment to every paragraph block as well as the document default so sentence direction, punctuation placement, and cursor movement follow the selected mode immediately.
  - Only the editor and preview panes follow the document direction; the surrounding window chrome, toolbar, menus, dialogs, empty states and formatting placeholders stay fixed in English and remain readable. The Write pane formatting bar is always LTR, including its icon order and horizontal scrolling, even while the editor switches to RTL.
  - Code blocks stay left-to-right and left-aligned in both panes, including inside a right-to-left editor pane.
- **RTL typography and example documents**
  - Vazirmatn (Regular through ExtraBold) is bundled for UI and RTL prose, so Arabic and Persian typography is available offline.
  - Arabic and English example documents are no longer compiled into the binary; installers place them in an `examples` folder beside the executable. `--sample ar|en` loads them from there when present, and startup restores the previous session tabs (or a blank untitled tab on a fresh launch).
  - All UI chrome, placeholders, dialogs, tooltips and formatting snippets are English-only, regardless of document direction.
  - Cormorant Garamond (Regular through Bold) drives the Eddora wordmark and display headings in LTR previews; JetBrains Mono is bundled for code.
- **Code blocks that remain LTR**
  - In the preview, every fenced or indented code block is forced left-to-right and left-aligned with its own horizontal scroll area, even when its comments and strings are Arabic.
  - Fenced code blocks get lightweight syntax highlighting for common languages (QML, C-family, Python, JavaScript/TypeScript, JSON, YAML, Bash, SQL, HTML/XML, CSS, and more) and a click-to-copy button.
- **Live preview**
  - Headings, paragraphs, emphasis, strikethrough, inline code, links, nested block quotes, ordered/unordered/task lists, horizontal rules, GFM pipe tables, standalone images, Mermaid diagrams, and fenced/indented code.
  - Headings with following content show a chevron that collapses or expands their section; collapsing a heading hides nested headings and blocks until the next heading at the same or a higher level, and collapse state is kept while editing.
  - Reading mode is view-only: the editor is hidden, unfocused, and read-only so typing cannot alter the document while reading.
  - Links are restricted to safe schemes (`http`, `https`, `mailto`, `ftp`, `tel`); raw HTML in Markdown is escaped.
- **Mermaid diagrams**
  - Fenced ```` ```mermaid ```` blocks render offline to crisp SVG with a bundled JavaScript engine on Qt's QJSEngine — no browser, WebView or network access.
  - Supports Mermaid flowcharts, sequence diagrams, state diagrams, class diagrams, ER diagrams and XY charts, including Arabic labels in RTL documents.
  - Diagrams keep their own left-to-right card with a copy-source action; invalid or unsupported diagrams keep the source visible with a clear error message, and diagrams are embedded in HTML and PDF exports.
- **Nordic dark and light themes**
  - Two complete hand-tuned palettes with persisted preferences; the preview always uses the ivory-paper tokens.
- **A comfortable editor**
  - Live Markdown styling in both Write and Split modes: Markdown markers stay visible while headings scale to their preview hierarchy, bold/italic/strikethrough render inline, links and inline code are styled, and fenced code blocks appear on dark Nordic code cards.
  - Formatting bar at the top of the Write pane with Bold, Italic, Strikethrough, Inline code, Code block, Quote, Heading 1/2/3/4, Bulleted/Numbered/Task list, Link, Insert table, Undo, Redo, Edit history and a Spell check toggle.
  - Spell checking through the operating system's native spell service (Windows Spell Checking API, macOS `NSSpellChecker`, or Linux Enchant when installed) with bundled English and Arabic word lists as an offline fallback. Language is detected automatically by script and dictionary-hit scoring, with a persisted language picker for manual override; probable typos are underlined, the status bar reports the typo count, and the formatting bar has a persisted spell-check toggle. Clicking or right-clicking an underlined word opens a suggestion popup with OS/offline suggestions, Ignore once and Add to dictionary. Code blocks, inline code, URLs and Markdown syntax are never flagged.
  - Local, git-like edit history per tab: snapshots are captured automatically after typing pauses and on save, manual snapshots can be added, and any earlier revision can be previewed and restored without erasing newer work. History is kept in memory for untitled tabs and persisted as JSON under the app data `history/` folder for file-backed documents (`%APPDATA%\Eddora\Eddora\history` on Windows, `~/.local/share/Eddora/Eddora/history` on Linux, `~/Library/Application Support/Eddora/Eddora/history` on macOS).
  - Advanced find and replace (`Ctrl+F`, `Ctrl+H`): match case, whole word and regular-expression toggles, live match count, previous/next navigation with wrap-around, replace current, replace all, regex capture replacements (`$1`, `${name}`, `$&`, `$$`) and `Esc` to close.
  - Markdown lists continue naturally on Enter: bullet, numbered and task items start the next line at the same indentation and level (numbered items increment, tasks start unchecked); pressing Enter on an empty list item removes its marker and returns to a normal line.
  - Task checkboxes in the preview are clickable and toggle the matching `- [ ]` / `- [x]` marker in the Markdown source.
  - Optional line wrapping, draggable split handle, zoomable text size, and a status bar with line/column, word count, character count and typo count.
  - Toggleable scroll sync in the editor and preview headers keeps both panes at the same relative scroll position while you scroll either one; the preference is remembered between sessions.
  - A focused title-bar menu for document operations, export and help, with recent documents in a hover-open submenu; theme switching stays in the header button and `Ctrl+Shift+D`, while find/replace and tab closing live on their shortcuts and pane controls. Community links and diagnostic copying live at the bottom of the About dialog.
  - A **Keyboard shortcuts** reference in the title-bar menu (also opened with `F1` or `Ctrl+/`) lists every shortcut by document, find and replace, view, heading and formatting group.
  - Reliable editor and preview scrollbars: the editor's themed bars track the full viewport height, and the preview scrolls through a dedicated vertical Flickable with a draggable bar.
  - Tooltips are aligned to the centre of their controls and flip above controls near the bottom edge.
- **Export to HTML and PDF**
  - Export the current document as a self-contained HTML page with inline Nordic paper styling, embedded Mermaid SVG diagrams and local or external images embedded as base64 data URIs.
  - Export as an A4 PDF with per-block RTL/LTR direction, Arabic shaping, syntax-highlighted code blocks, Mermaid diagrams and local or external images fetched and embedded in the PDF.
- **Desktop integration**
  - Frameless window with custom caption buttons, edge resizing, drag-to-move, and double-click to maximize. Window size and maximized state are remembered between sessions.
  - Multi-tab editing: `Ctrl+N` opens a new tab, `Ctrl+O`, recents and drag-and-drop reuse a pristine tab or open a new one, and clicking an already-open file focuses its tab. Each tab keeps its own text, file path, dirty state and direction, switches with `Ctrl+Tab` / `Ctrl+Shift+Tab`, and closes with `Ctrl+W` or its hover close button. The last session's tabs (including unsaved drafts) reopen on the next launch, with clean file tabs reloaded from disk.
  - Save, save as, recent files, and an unsaved-changes guard with Save / Don't save / Cancel that also walks through every dirty tab before the window closes.
  - Core editing, preview and diagrams work offline; fonts, icons and logos are compiled into the executable, while example documents are installed beside it in an `examples` folder by the installers. Exporting a document that references an external image fetches that image only for the export.

## Screenshots

| Light theme, English document (LTR) | Light theme, Arabic document (RTL) |
| :---: | :---: |
| ![Light theme, English document](docs/screenshots/light-ltr.png) | ![Light theme, Arabic document](docs/screenshots/light-rtl.png) |

| Code blocks, tables and tasks in Arabic RTL | Title-bar menu |
| :---: | :---: |
| ![Light theme RTL features](docs/screenshots/light-features-rtl.png) | ![Dark RTL menu](docs/screenshots/dark-menu-rtl.png) |

| Dark theme Arabic RTL features | English document with editor set to RTL |
| :---: | :---: |
| ![Dark theme RTL features](docs/screenshots/dark-features-rtl.png) | ![English document forced to RTL](docs/screenshots/forced-rtl-english.png) |

| Mermaid diagrams rendered offline |
| :---: |
| ![Light theme Mermaid diagrams](docs/screenshots/light-mermaid.png) |

More screenshots (about dialog, unsaved-changes dialog) are in [`docs/screenshots`](docs/screenshots).

## Building

Requirements:

- Qt **6.5 or newer** with `Core`, `Gui`, `Qml`, `Quick`, `QuickControls2`, `Svg`, and `Test` development modules; `QtQuick.Dialogs` is loaded from the Qt installation at runtime.
- CMake 3.21+
- A C++17 compiler

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/<toolchain>
cmake --build build
```

Run it:

```bash
./build/eddora                         # Linux
./build/eddora.exe                     # Windows
./build/eddora.app/Contents/MacOS/eddora   # macOS
```

### Windows example (MinGW + Ninja)

```powershell
$env:PATH = "D:\Qt\6.9.3\mingw_64\bin;D:\Qt\Tools\mingw1310_64\bin;D:\Qt\Tools\Ninja;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="D:/Qt/6.9.3/mingw_64" `
  -DCMAKE_CXX_COMPILER="D:/Qt/Tools/mingw1310_64/bin/g++.exe"
cmake --build build
```

For a standalone Windows folder, run `windeployqt build\eddora.exe` once. Runtime outputs are pinned to the build root for both single- and multi-config generators, so `build\eddora.exe` and `build\tst_markdown.exe` stay in stable paths.

Example documents are not compiled into the binary. Installers place `resources/samples/*.md` in an `examples` folder beside the executable; for local development copy them there before using `--sample`:

```powershell
Copy-Item -Recurse resources\samples build\examples -Force
```

### Tests

```bash
ctest --test-dir build --output-on-failure
```

The Qt Test suite covers multi-tab document state and switching, last-session tab persistence/restore, Markdown block/inline parsing, HTML escaping, URL sanitization, editor list continuation and checklist toggling, find/replace literal and regular-expression matching with capture replacements, code-block LTR output and syntax highlighting, offline Mermaid SVG rendering and fallback, lists/task lists, nested quotes, tables, image URL resolution, document statistics, auto direction detection, per-block paragraph direction detection, editor direction persistence, scroll-sync persistence, window-state persistence, example document loading from files, save/load round-trips, self-contained HTML/PDF export and remote image embedding in PDF export, native/offline spell checking with language preferences, protected Markdown ranges, suggestions, personal/ignored words, and edit-history snapshots/restore plus persistence. Test runs use a temporary settings file (`EDDORA_TEST_SETTINGS`) and never touch your real preferences.

## Command line

```text
eddora [file]
  --sample ar|en       Load an example document from examples/ beside the executable
  --theme dark|light   Start with a specific theme
  --direction auto|rtl|ltr   Override editor pane direction
  --view edit|split|preview
  --size WxH           Initial window size, e.g. 1360x860
  --screenshot path    Render the window to a PNG and exit (handy for docs/CI)
  --eval "<expr>"      Evaluate a QML expression on the main window after startup
                       (developer utility; combine with --screenshot to capture a state)
```

Starting `eddora` without a file restores the tabs from the last session. For example, this captures the opened title-bar menu with the Arabic example (after copying the local `examples` folder as above):

```bash
./build/eddora --sample ar --theme dark --eval "openBrandMenu()" --screenshot menu.png
```

## Keyboard shortcuts

| Action | Shortcut |
| :--- | :--- |
| New tab | `Ctrl+N` |
| Open file (reuses a pristine tab or opens a new one) | `Ctrl+O` |
| Close tab | `Ctrl+W` |
| Next / previous tab | `Ctrl+Tab` / `Ctrl+Shift+Tab` |
| Save / Save as | `Ctrl+S` / `Ctrl+Shift+S` |
| Export HTML / PDF | `Ctrl+Shift+H` / `Ctrl+Shift+P` |
| Find and replace / Replace | `Ctrl+F` / `Ctrl+H` |
| Next / previous match | `Enter` / `Shift+Enter` in the find panel, or `F3` / `Shift+F3` |
| Close find panel | `Esc` |
| Quit | `Ctrl+Q` |
| Bold | `Ctrl+B` |
| Italic | `Ctrl+I` |
| Link | `Ctrl+K` |
| Inline code | `Ctrl+E` |
| Code block | `Ctrl+Shift+E` |
| Heading 1 / 2 / 3 / 4 | `Ctrl+1` / `Ctrl+2` / `Ctrl+3` / `Ctrl+4` |
| Write / Split / Read view | `Ctrl+Shift+1` / `Ctrl+Shift+2` / `Ctrl+Shift+3` |
| Cycle active pane direction | `Ctrl+Shift+X` |
| Edit history | `Ctrl+Shift+G` |
| Toggle theme | `Ctrl+Shift+D` |
| Larger / smaller / reset text | `Ctrl+=` / `Ctrl+-` / `Ctrl+0` |
| Keyboard shortcuts | `F1` / `Ctrl+/` |
| Close menu or dialog | `Esc` |
| Undo / Redo (in the editor) | `Ctrl+Z` / `Ctrl+Y` |

## Written in Markdown

````markdown
# عنوان

نص **عريض**، *مائل*، `كود مضمّن` و[رابط](https://example.com).

> اقتباس
>
> - العنصر الأول
> - العنصر الثاني

- [x] مهمة مكتملة
- [ ] مهمة متبقية

```python
# Code blocks are always rendered left-to-right.
def greet(name: str) -> str:
    return f"مرحبًا، {name}!"
```

```mermaid
flowchart LR
  Write[اكتب] --> Preview[عاين]
```

| الميزة | الحالة |
| :--- | :---: |
| من اليمين إلى اليسار | ✅ |
````

## Project layout

```text
AGENTS.md                  Contributor and agent guide (Git workflow + brand rules)
LICENSE                    GNU GPL v3.0 or later (application code)
TRADEMARK.md               Eddora brand and trademark policy
CHANGELOG.md               Release history and change notes
CMakeLists.txt
src/
  main.cpp                 App bootstrap, font loading, window icon, CLI, QML engine
  appcontroller.*          Persisted preferences, clipboard, URL opening
  documentcontroller.*     Multi-tab document state, session persistence, file I/O, recents, stats, auto-RTL
  documentexporter.*       Self-contained HTML and PDF export
  markdownediting.*        List Enter continuation, task toggle and find/replace helpers
  markdownparser.*         Markdown block/inline parser + code syntax highlighter
  mermaidrenderer.*        Offline Mermaid-to-SVG renderer on QJSEngine
  markdownhighlighter.*    Editor QSyntaxHighlighter
  editorbridge.*           Attaches the highlighter, direction, spell-check status and edit helpers to the QML TextArea
  spellchecker.*           Spell-check orchestration, script/language detection, suggestions and offline fallback
  spellbackend.*           Native OS spell-check bridge (Windows ISpellChecker, Linux Enchant)
  spellbackend_mac.mm      macOS NSSpellChecker bridge
qml/
  Main.qml                 Frameless window, header, tabs, workspace, dialogs
  DocumentTabs.qml         Document tab strip with dirty markers and close actions
  Theme.qml                Nordic light/dark palettes, paper and code tokens
  EditorPane.qml           Source editor, top formatting bar, direction switch, formatting commands, spell popups and language picker
  HistoryDialog.qml        Edit history timeline, revision preview, restore and manual snapshot dialog
  PreviewPane.qml          Live preview host and vertical Flickable scrolling
  BlockView.qml            Renders parsed blocks with collapsible headings (recursive block quotes)
  NordicRule.qml           Gold diamond H1 ornament
  CodeBlock.qml            Always-LTR code block with copy button
  MermaidBlock.qml         Mermaid diagram card with copy and error fallback
  TableBlock.qml           GFM table renderer
  Icon.qml, IconButton.qml, WindowButton.qml, AppButton.qml,
  AppScrollBar.qml, Segmented.qml, MenuRow.qml, AppToolTip.qml
tests/
  tst_markdown.cpp         Qt Test suite
resources/
  fonts/                   Vazirmatn, Cormorant Garamond, JetBrains Mono + OFL
  icons/                   Eddora logo/ico/icns/png + Windows RC + Lucide + Mimora
  dictionaries/            Offline English (Unlicense) and Arabic (Hunspell) word lists + licenses
  samples/                 Example docs installed to examples/ beside the executable (not compiled in)
packaging/
  windows/eddora.iss       Inno Setup installer definition
  linux/                   Desktop entry and launcher icon
  flatpak/                 AppStream metainfo
dev.mimora.eddora.yml      Flatpak manifest (org.kde.Sdk//6.9)
site/                      Static landing page for https://eddora.mimora.dev
.github/workflows/
  release.yml              Tag-triggered Windows/macOS/Linux release pipeline
  release-retry.yml        Retries failed release jobs when hosted runners are busy
  pages.yml                GitHub Pages deployment for site/
  pages-retry.yml          Retries failed landing-page deployments
docs/
  Eddora Nordic App Branding Board.png
  mimora-agents-template.md Reusable Mimora Team app AGENTS.md baseline
  screenshots/             Curated release screenshots
resources/vendor/          Bundled Mermaid JavaScript renderer + third-party licenses
  landing-preview/         Desktop and mobile captures of the landing page
```

## Downloads, packaging and releases

Pushing a `v*` tag triggers [`.github/workflows/release.yml`](.github/workflows/release.yml), which builds and tests Eddora with Qt 6.9.3 and publishes a GitHub Release with:

| Platform | Release asset |
| --- | --- |
| Windows 10/11 (x64) | `Eddora-<version>-windows-x64-setup.exe` (Inno Setup installer) |
| macOS (Apple silicon) | `Eddora-<version>-macos-arm64.dmg` |
| macOS (Intel) | `Eddora-<version>-macos-x64.dmg` |
| Linux (x86_64) | `Eddora-<version>-linux-x86_64.AppImage` |
| Linux (x86_64) | `Eddora-<version>-linux-x86_64.flatpak` |
| Checksums | `SHA256SUMS.txt` |

- **Windows:** `windeployqt --compiler-runtime` stages the Qt runtime plus the `examples` folder, then `packaging/windows/eddora.iss` creates a per-user-capable installer with Start Menu/optional desktop shortcuts, license page and Eddora setup icon. `eddora.exe` embeds the multi-size `resources/icons/eddora.ico` and Mimora Team VERSIONINFO from `resources/icons/eddora.rc`.
- **macOS:** the app bundle is built as `Eddora.app` with `eddora.icns`, `Contents/MacOS/examples`, deployed with `macdeployqt -qmldir=qml`, ad-hoc signed, and packed into a drag-to-Applications DMG. Both Intel (`x86_64`) and Apple-silicon (`arm64`) slices are cross-built on Intel runners from Qt's universal macOS package, which avoids waiting for constrained GitHub-hosted arm64 runners; tests run on the Intel slice. The app is not notarized unless Apple signing secrets are added. [`.github/workflows/release-retry.yml`](.github/workflows/release-retry.yml) automatically reruns failed release jobs up to three attempts for transient runner issues.
- **Linux AppImage:** built on Ubuntu 22.04 with `linuxdeploy` and `linuxdeploy-plugin-qt`, using `packaging/linux/dev.mimora.eddora.desktop`, its 256px launcher icon, and `usr/bin/examples`.
- **Linux Flatpak:** built from `dev.mimora.eddora.yml` on `org.kde.Sdk//6.9`; the CMake install rules ship the desktop entry, AppStream metainfo, hicolor icons, `LICENSE` and `bin/examples`.
- Installer, DMG and AppImage artifacts are not commercially code-signed; Windows SmartScreen or Gatekeeper may ask for confirmation.

## Landing page (GitHub Pages)

The static landing page lives in [`site/`](site) and is published to **https://eddora.mimora.dev** by [`.github/workflows/pages.yml`](.github/workflows/pages.yml) on pushes to `main` that affect the site. It has no build step and no external dependencies: fonts are self-hosted WOFF2 files, screenshots are WebP copies of `docs/screenshots`, and the official Mimora wordmarks come from [mimora-team/website](https://github.com/mimora-team/website). Its editorial identity leads with **Write your own saga.**, uses generic RTL/LTR language without naming a specific language, and offers dark and light themes with real application screenshots. Desktop and mobile captures live in [`docs/landing-preview`](docs/landing-preview).

- [`.github/workflows/pages-retry.yml`](.github/workflows/pages-retry.yml) automatically reruns failed landing-page deployments up to three attempts for transient Pages/artifact API failures.

To enable it on the repository:

1. **Settings → Pages → Build and deployment → Source:** `GitHub Actions`.
2. **Settings → Pages → Custom domain:** `eddora.mimora.dev` (the artifact also contains `site/CNAME`).
3. At the DNS provider, create `CNAME eddora → mimora-team.github.io`; GitHub provisions the TLS certificate.

Preview locally without any tooling:

```bash
python -m http.server 8000 --directory site
# open http://localhost:8000 (add ?theme=light to inspect the light theme)
```

## Community & support

- [GitHub Discussions](https://github.com/mimora-team/eddora/discussions) — ask questions in [Q&A](https://github.com/mimora-team/eddora/discussions/categories/q-a), share and vote on ideas in [Ideas](https://github.com/mimora-team/eddora/discussions/categories/ideas), and talk about the project in [General](https://github.com/mimora-team/eddora/discussions/categories/general).
- [Report a bug](https://github.com/mimora-team/eddora/issues/new?template=bug_report.yml) or [request a feature](https://github.com/mimora-team/eddora/issues/new?template=feature_request.yml). The About dialog links to these forms and includes **Copy diagnostics**, which copies version, OS, architecture, Qt, theme, view mode and editor direction without document content or file paths.
- Read [SUPPORT.md](SUPPORT.md) for where to get help, and [SECURITY.md](SECURITY.md) for reporting vulnerabilities privately through GitHub Security Advisories.

## Design notes

- **Parsing:** The C++ parser produces a list of block objects. Inline Markdown is converted to a small, safe subset of rich-text HTML with colors supplied by the palette. The QML preview renders blocks with native items, which allows real rounded code cards, tables, task checkboxes, gold ornaments and mirrored list markers that a single rich-text document could not provide.
- **RTL in the preview:** The parser tags every heading, paragraph, list item, quote, and table with its own `rtl` direction derived from its first strong directional letter. `PreviewPane` does not mirror the whole document; each `BlockView` (and each list row) enables `LayoutMirroring` from its own block direction, while code and table cells explicitly opt out where literal direction or alignment is required. This lets mixed RTL/LTR paragraphs coexist in one preview. `PreviewModel.applyHeadingCollapse` annotates headings with stable keys and section sizes, filters hidden blocks for collapsed sections, and `PreviewPane` keeps the collapsed-heading map while live edits re-parse the document.
- **Code blocks:** Code HTML gets a left-to-right mark (`U+200E`) at the start of every line, uses non-breaking spaces to preserve indentation, and disables layout mirroring on the code text and its flickable, so no RTL document can flip or right-align it.
- **Mermaid diagrams:** `MarkdownParser` turns ```` ```mermaid ```` fences into `mermaid` blocks by rendering the source through `MermaidRenderer` on a single lazily created `QJSEngine` running the bundled `beautiful-mermaid`/ELK JavaScript. The generated SVG is stripped of web-font imports and CSS variables, inlined with concrete Nordic paper colors, and stored on the block for the QML card, HTML export and PDF export. Invalid diagrams keep the raw source with an error message instead of failing the document.
- **Ivory paper preview:** Preview tokens live in `Theme.paperPalette`, independent of the dark/light chrome palette, so the document sheet and its typography stay consistent while the surrounding workspace changes theme.
- **Editor highlighting and code blocks:** `EditorBridge` receives the QML `TextArea`'s `QTextDocument` and installs a `QSyntaxHighlighter`. It also applies left-to-right block formatting to fenced code lines so they render LTR and left-aligned even inside an RTL editor paragraph. Formatting commands operate on plain text ranges and keep the Markdown source portable.
- **Pane direction and scrollbars:** the editor-header pill switches `App.editorDirectionMode` between `auto`, `rtl`, and `ltr`; the preview has no direction control and derives each block's direction from the parser output while its empty state follows `Theme.previewRtl = Doc.autoRtl`. `EditorBridge` applies the matching `QTextOption` direction and explicit block-level direction/alignment to every paragraph, and overrides fenced code block lines to LTR/left-aligned block formats; the editor `TextArea` opts out of `LayoutMirroring` and uses explicit left/right alignment. The preview uses a Flickable with explicit `contentHeight`, and the editor's custom `AppScrollBar`s are bound to the full ScrollView viewport. Scroll sync is a persisted `App.syncScroll` preference; scrolling either pane emits `userScrolled()` and the other pane applies the same normalized scroll ratio.
- **Nordic palette and contrast:** icons are rasterized as tinted SVG data URLs (rather than shader colorization) so every toolbar, menu, theme and caption glyph uses the active foreground color in both themes; preview links use a deeper Nordic blue for stronger contrast on the ivory paper; active pane toggles use a deep blue surface with rune-gold foreground in the dark theme.
- **Find and replace:** `MarkdownEditing::findMatches` computes non-overlapping literal or regular-expression matches with case-sensitive, whole-word and regex options, and expands regex replacement templates (`$1`…`$99`, `${name}`, `$&`, `$$`, `\n`, `\t`, `\\`). `EditorBridge::applyReplacements` applies one or many edits in a single `QTextCursor` edit block so undo stays atomic. `EditorPane` hosts the floating find/replace panel over the top of the Write pane with live match counts, wrap-around navigation and match highlighting via the editor selection.
- **Export:** `DocumentExporter` reuses `MarkdownParser` so exported documents inherit the same safe inline HTML, syntax highlighting and per-block direction metadata as the live preview. HTML exports embed local images and fetched external `http`/`https` images as base64 data URIs with inline paper styling; PDF exports render through `QTextDocument` and `QPdfWriter` on A4 pages with the bundled fonts and embed local and remote images as document resources. Remote image requests follow safe redirects with a timeout and response-size cap, and failures fall back to the image alt text.
- **Spell checking:** `SpellChecker` uses the operating system's native spell service when available (`SpellNative` wraps Windows `ISpellChecker`, macOS `NSSpellChecker`, and dynamically loaded Linux Enchant) and keeps bundled English and Arabic word lists as an offline fallback. `SpellNative` exposes installed language tags; automatic detection filters candidates by script, scores them against the block's words, remembers a per-script language, and keeps a persisted manual override (`App.spellLanguage`). `MarkdownHighlighter` merges spelling underline formats with syntax colours and skips fenced code, inline code, link destinations and URLs. Clicking/right-clicking an underlined word opens suggestions (`EditorBridge::spellingInfoAt`) with replace, Ignore once and Add to dictionary (personal words persist in QSettings `spellPersonalWords`). Known product and Markdown terms are allow-listed; the bundled sample documents stay flag-free.
- **Edit history:** `DocumentController` keeps a bounded list of snapshot revisions per tab. A debounced timer records edits after typing pauses, saves relabel the latest edit snapshot, and opening/restoring/saving records initial or restore revisions. Line-level LCS stats produce `+added / −removed` line counts for the history dialog. Restoring preserves current work as a revision first and prepends a new restore revision, so history is non-destructive. File-backed histories are stored as compact JSON under the app data `history/` folder keyed by a SHA-256 hash of the document path.
- **Title-bar menu:** The brand menu is grouped into Document, Export and Help. Recent documents open in a second-level submenu with per-file removal and clear-all, while community links live at the bottom of the About dialog and `Copy diagnostics` stays in its pinned footer. The Write pane formatting bar opts out of `LayoutMirroring` so it remains LTR in RTL documents.
- **Tooltips and window state:** all custom tooltips go through `AppToolTip`, which centres the popup on its control and flips it above when near the bottom of the window. `AppController` persists the last windowed size and maximized state in `QSettings` and restores them on startup.
- **Frameless window:** The title bar uses `startSystemMove`, edges/corners use `startSystemResize`, and caption buttons are custom styled. Caption buttons stay on the physical top-right in RTL, matching desktop conventions.

## Copyright and licenses

**Eddora — Copyright © 2026 Mimora Team (https://mimora.dev).**

Eddora is designed and maintained by [Mimora Team](https://mimora.dev).

Eddora's application code is free software: you can redistribute it and/or modify it under the terms of the **GNU General Public License** as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. See [`LICENSE`](LICENSE) for the full license text.

The Eddora name, logo, app icon, visual identity, website artwork and screenshots are brand assets of Mimora Team and are **not** licensed under the GPL. See [`TRADEMARK.md`](TRADEMARK.md) for the brand policy. Mimora brand assets are taken from the official [Mimora website repository](https://github.com/mimora-team/website) without redrawing.

Bundled third-party components keep their own licenses:

- **Qt 6** (The Qt Company) — dynamically linked under the GNU Lesser General Public License v3 / Qt Commercial License.
- **Vazirmatn** by Saber Rastikerdar — SIL Open Font License 1.1. See `resources/fonts/Vazirmatn-OFL.txt`.
- **Cormorant Garamond** by Christian Thalmann — SIL Open Font License 1.1. See `resources/fonts/CormorantGaramond-OFL.txt`.
- **JetBrains Mono** by JetBrains — SIL Open Font License 1.1. See `resources/fonts/JetBrainsMono-OFL.txt`.
- **Lucide icons** - ISC License. See `resources/icons/LICENSE`.
- **beautiful-mermaid** (Craft Docs) - MIT License. See `resources/vendor/beautiful-mermaid.LICENSE.txt`.
- **elkjs** (Kieler project) - Eclipse Public License 2.0. See `resources/vendor/elkjs.LICENSE.md`.
- **entities** (Felix Böhm) - BSD 2-Clause License. See `resources/vendor/entities.LICENSE.txt`.
- **english-words** (dwyl / Infochimps) - The Unlicense (public domain). See `resources/dictionaries/en-UNLICENSE.txt`.
- **Hunspell Arabic dictionary** (Mohamed Kebdani, Taha Zerrouki / Ayaspell) - GPL-2.0 / LGPL-2.1 / MPL-1.1 tri-license. See `resources/dictionaries/ar-COPYING.txt` and `resources/dictionaries/ar-AUTHORS.txt`.
- **Linux Enchant** (if present at runtime) - dynamically loaded LGPL-2.1 library; no headers or binaries are bundled.
- **Windows Spell Checking API / macOS NSSpellChecker** - operating-system services used when available.
- **Eddora name, logo and Nordic branding** - see `docs/Eddora Nordic App Branding Board.png` and [`TRADEMARK.md`](TRADEMARK.md).

The bundled Mermaid renderer JavaScript and its license texts live under `resources/vendor/`; see `resources/vendor/README.md` for versions and the source patches used for QJSEngine compatibility.

The fonts, icons and logos are compiled as Qt resources so Eddora does not require network access or system-installed fonts.
