# AGENTS.md — Eddora contributor and agent guide

This file is the working agreement for every human or automated contributor to
this repository. Eddora is a Mimora Team app and follows the shared baseline in
[`docs/mimora-agents-template.md`](docs/mimora-agents-template.md); read both
before touching branches, code, branding, docs, packaging or releases. The
shared baseline is authoritative for organization-wide ownership, official
assets, Git and release integrity, and security. Its design, RTL and delivery
rules are strong defaults that Eddora follows unless a documented deviation
below says otherwise. This file records Eddora's concrete profile,
implementation and product-specific rules. Where Eddora adds a stricter rule,
the stricter rule applies. The Git rules below are mandatory.

## Shared Mimora baseline

The reusable guide in
[`docs/mimora-agents-template.md`](docs/mimora-agents-template.md) defines the
Mimora-wide rules for app repositories: ownership and legal notices, naming,
the Nordic design palette and typography, themes, RTL and Arabic-reference
samples, the Git and commit workflow, versioning and release distribution,
landing pages, security, verification, documentation and the project-specific
appendix template.

Eddora follows that baseline and implements its strong defaults with the
product choices recorded below. When a rule changes for every Mimora app,
update the shared template; when a rule is Eddora-only, update this file.
Record any future adaptation of a strong default under
[Eddora deviations from shared defaults](#eddora-deviations-from-shared-defaults).

## Project

**Eddora** is a desktop Markdown editor built with **Qt 6 and QML**, with
first-class right-to-left (RTL) writing support. Its brand promise is
`WRITE • ORGANIZE • EXPLORE`: a calm Nordic interface with an ivory-paper
preview, deep Nordic blue surfaces and restrained rune-gold details.

Core capabilities:

- Live Markdown preview: headings, paragraphs, emphasis, links, block quotes,
  nested lists, task lists, GFM tables, images, rules and code blocks.
  Headings with content can be collapsed and expanded in the preview; a
  collapsed section hides nested headings and blocks until the next heading at
  the same or a higher level.
- Editor list workflow: pressing Enter in a non-empty bullet, numbered or task
  item continues the same list at the same indentation (numbered items
  increment, task items start unchecked); pressing Enter on an empty list item
  removes the marker and leaves a normal line. Preview task checkboxes toggle
  the matching Markdown source line on click.
- Advanced find and replace in the Write pane: `Ctrl+F` opens the find panel,
  `Ctrl+H` focuses replacement, with match-case, whole-word and regular
  expression options, live match counts, wrap-around previous/next navigation,
  replace current/all, regex capture replacements and `Esc` to close.
- Spell checking in the Write pane using native OS spell services (Windows
  `ISpellChecker`, macOS `NSSpellChecker`, Linux Enchant when installed) with
  bundled English/Arabic word lists as an offline fallback. Language is
  auto-detected from script plus dictionary-hit scoring and can be overridden
  manually; probable typos are underlined, the status bar reports the count,
  and the formatting bar has a persisted spell-check toggle. Clicking or
  right-clicking an underlined word opens suggestions with Ignore once and
  Add to dictionary. Code blocks, inline code, URLs and Markdown syntax are
  never flagged.
- Git-like local edit history per tab (`Ctrl+Shift+G`): automatic snapshots
  after typing pauses and on save, manual snapshots, line-change stats,
  non-destructive restore, and persisted history for file-backed documents.
- Focused title-bar menu (Document, Export, Help) with a Recent documents
  submenu; community links and diagnostics live at the bottom of About.
- Code blocks are **always LTR** (left-to-right) and left-aligned, even inside
  an RTL document; the Write pane formatting bar also stays LTR in RTL docs.
- Mermaid diagrams: fenced ```` ```mermaid ```` blocks render offline to inline
  SVG on Qt's QJSEngine, with themed diagram cards, copy-source action, source
  fallback on errors, and inline SVG in HTML/PDF exports.
- RTL support: manual `Auto`, `RTL` and `LTR` direction for the editor pane;
  the preview detects direction per paragraph/block automatically and cannot be
  switched manually; the surrounding chrome, menus, dialogs, empty states and
  formatting placeholders stay in English; the surrounding chrome stays fixed
  LTR; Vazirmatn for RTL prose; Arabic is the reference RTL language for
  example documents, docs and screenshots. Editor-pane code blocks are always
  LTR and left-aligned, even inside RTL paragraphs.
- Dark and light themes with persisted preferences, plus persisted window size,
  maximized state, scroll-sync toggle and last-session tabs restored on startup
  (including unsaved drafts; clean file tabs reload from disk).
- Arabic and English example documents are no longer compiled into the
  binary; installers place them in an `examples` folder beside the executable
  and `--sample ar|en` loads them from there when present.
- Desktop features: multi-tab editing with a tab strip, per-tab dirty state
  and close guards, file open/save/save as, recents submenu, unsaved-changes
  guard, drag and drop, formatting bar at the top of the Write pane (including
  H3/H4, table insertion, spell-check toggle, edit history, undo/redo),
  shortcuts, zoom, wrap toggle, aligned tooltips, scroll-synchronized editor
  and preview panes, and a draggable editor/preview splitter.

## Git workflow (mandatory)

### Branch model

- **`main` is release-only.**
  - Never develop, refactor, rename, format or “quickly fix” directly on `main`.
  - `main` advances only when a release is actually being prepared: merge the
    tested `dev` branch into `main` with `--no-ff`, then create an annotated
    release tag (`vX.Y.Z`).
  - Do not merge feature branches directly into `main`.
- **User approval gate (mandatory).**
  - Never merge a feature, fix or docs branch into `dev` and never push `dev`
    until the user has checked the build, tests, screenshots or behaviour and
    explicitly approved the implementation.
  - Present the verified results on the working branch and wait for approval.
    While approval is pending, leave the working branch checked out and state
    clearly that `dev` has not been updated or pushed.
- **`dev` is the integration and working branch.**
  - Every feature, fix and documentation task starts from up-to-date `dev` and
    is merged back into `dev` only after explicit user approval.
  - `dev` must build and pass its tests after every approved feature merge.
  - Leave the checkout on `dev` when a task is finished and approved; while
    approval is pending, keep the working branch checked out.
- **Feature branches** use `feature/<short-kebab-name>` (or `fix/<...>`,
  `docs/<...>` for non-feature work).
  - One branch = one coherent feature or concern.
  - **A feature branch must contain several small, logical commits** — do not
    squash a feature into one giant commit. Split by concern (for example:
    assets, implementation, tests, docs).
  - Merge completed feature branches into `dev` with **`--no-ff`** so the
    feature topology and its individual commits remain visible in history.
  - Merged feature branches may be kept locally for inspection; do not reuse
    them for new work.

### Day-to-day feature workflow

```bash
# 1. Start from the integration branch
git switch dev
git pull --ff-only            # when a remote is configured

# 2. Create the feature branch
git switch -c feature/<name> dev

# 3. Make several focused commits (see commit rules below)
git add <paths>
git commit -m "feat(scope): ..."

# 4. Verify the feature branch (build, tests, UI screenshots if visual)

# 5. Present the results and wait for explicit user approval
#    Do not merge into dev or push dev while approval is pending.

# 6. After approval, integrate back into dev with a true merge commit
git switch dev
git merge --no-ff feature/<name> -m "Merge feature/<name> into dev"

# 7. Re-run verification on the merge result and push dev
```

### Release workflow

Only perform a release when the task says a release is prepared (or the user
asks for one). A release promotes the tested `dev` state, not an arbitrary
feature branch:

```bash
# preconditions: dev is green, working tree clean, screenshots/docs current
git switch main
git merge --no-ff dev -m "chore(release): vX.Y.Z"
git tag -a vX.Y.Z -m "Eddora vX.Y.Z"
git switch dev
git push origin dev main --tags
```

- Create the annotated tag on the release merge commit on `main`.
- Do not tag or publish a release until the `Tests` workflow is green on `dev`;
  `release.yml` also calls that workflow and waits for every platform test to
  pass before packaging or publishing.
- Never rewrite published history or force-push `main`.
- If `origin` is unavailable, stop after creating local commits and report that
  nothing could be pushed.

## Commit conventions

- Use **Conventional Commits**: `feat(scope):`, `fix(scope):`, `docs(scope):`,
  `test(scope):`, `build(scope):`, `chore(scope):`, `refactor(scope):`,
  `style(scope):`, `perf(scope):`.
- Write the subject in the imperative mood, lower-case after the prefix, no
  trailing period, ideally 72 characters or fewer.
- Use the body to explain **why** and any behaviour that is not obvious from
  the diff. Wrap body lines at 72 characters.
- Keep each commit to one logical change. Do not mix a rename, a theme change,
  new screenshots and unrelated cleanup in the same commit.
- Stage explicit paths (`git add <paths>`) rather than blindly staging
  everything. Never commit `build/`, `screenshots/`, IDE files, logs, local
  test artifacts or secrets.
- Commit documentation and screenshots with the feature they describe, or in
  a dedicated docs feature branch when they are a cross-cutting refresh.
- Rewriting `main` or `dev` history is forbidden. Do not amend or force-push
  commits that have already been pushed.

## Required verification

Before merging a feature branch into `dev`, and again on the merge result:

1. **Build** the desktop target with the active build directory:
   `cmake --build build`.
2. **Run tests**: `ctest --test-dir build --output-on-failure`. The Qt Test
   suite covers Markdown parsing, list continuation/checklist toggling, LTR code
   output, RTL detection, multi-tab sessions and file round-trips. On headless
   Linux runners set `QT_QPA_PLATFORM=offscreen` so the Qt platform plugin does
   not require an X server.
3. **Smoke-test the running UI** when QML, theme, fonts, icons or examples
   changed. Example documents are not compiled into the binary; for local dev
   runs copy them beside `eddora.exe` first:
   ```powershell
   Copy-Item -Recurse resources\samples build\examples -Force
   .\build\eddora.exe --sample ar --theme dark --view split --size 1360x860 `
     --screenshot <temp-path>\shot.png
   ```
   Stderr must be empty. The `--eval "<qml expression>"` hook can capture
   states such as `openBrandMenu()`, `aboutOpen=true`, or a dirty-document
   confirm dialog. Verify list Enter continuation/empty-item removal, clicking
   a preview task checkbox, session-tab restore, and English-only UI text.
4. **Check RTL and LTR**: the editor direction pill must change editor text
   direction and paragraph alignment (RTL right-aligned, LTR left-aligned)
   while the preview detects direction per paragraph/block with no manual
   control and the window chrome stays fixed LTR. A mixed document must render
   both RTL and LTR paragraphs in one preview. Code blocks must remain
   left-to-right and left-aligned in both the preview and the editor pane,
   even inside an RTL document; Arabic text must use Vazirmatn with proper
   shaping. Toggling scroll sync and scrolling either split pane must move the
   other to the same relative position. Reading mode must stay read-only and
   the editor must keep its visual Markdown styling in Write and Split modes.
5. **Check the worktree** is clean (`git status`) and only intended files are
   staged.

## Brand, language and RTL rules

These are Eddora's concrete implementation of the shared Nordic design,
typography, RTL and Arabic-reference defaults. The visual source of truth is
`docs/Eddora Nordic App Branding Board.png`. Keep the app, docs and screenshots
aligned with it.

### Brand identity

- Name: **Eddora** (never “Markdower” or “Eddora Editor”). Tagline:
  `WRITE • ORGANIZE • EXPLORE`.
- Ownership: Eddora is a product of **Mimora Team**
  (https://mimora.dev). Keep the copyright notice `© 2026 Mimora Team` current
  in the about dialog, README, package metadata, installers, website footer
  and `LICENSE`. Use only official Mimora assets from
  https://github.com/mimora-team/website (never redraw or stretch them), and
  preserve the third-party license notices listed in README.md. Eddora application code is free software under GPL-3.0-or-later (`LICENSE`); the Eddora name, logo, icons and visual identity are brand assets covered by `TRADEMARK.md`.
- Logo: the serif **E** crossed by a quill inside a rounded square. Use the
  bundled `eddora-icon-dark` / `eddora-icon-light` assets (and monochrome mark
  where a neutral glyph is needed); do not draw an unrelated book icon or use
  emoji as a logo.
- Palette (brand constants, defined in `qml/Theme.qml`):
  - Nordic Blue `#0B2D4B` — primary ink/surfaces and primary actions.
  - Fjord Blue `#4A7CA6` — secondary blue, links and cool highlights.
  - Ivory Cream `#F7F6F1` — paper/preview, light surfaces and text on navy.
  - Stone Gray `#6B7280` — muted UI text and borders.
  - Rune Gold `#D4AF37` — restrained accent: heading rules, focus details,
    active controls and dark-theme primary emphasis.
- Typography:
  - **Vazirmatn** — UI and RTL (Arabic/Persian) prose, including headings in
    RTL documents.
  - **Cormorant Garamond** — Eddora wordmark and display headings in English /
    LTR documents.
  - **JetBrains Mono** — code, code blocks and code-block headers.
- Theme direction:
  - **Dark theme** is “Nordic night”: deep Nordic-blue window, chrome and
    editor, ivory text, rune-gold accents, and the preview rendered on an ivory
    paper sheet.
  - **Light theme** uses ivory-cream surfaces, Nordic-blue text and actions,
    fjord-blue secondary details and rune-gold accents.
  - **Code blocks are dark Nordic navy in both themes**, with light syntax
    colors, a language label and a copy action.

### RTL language for examples, docs and screenshots

- **Arabic is the reference RTL language** for bundled RTL examples, README
  examples, release screenshots and visual QA. Do not use Persian text or
  Persian-specific letters in RTL screenshots.
- **UI text is English-only.** Editor empty-state placeholder, preview empty
  state, dialogs, tooltips, menus, buttons and formatting placeholders inserted
  into new Markdown (for bold, links, tables, code blocks, etc.) must stay in
  English regardless of document direction. Arabic is only for example
  documents, docs, screenshots and user-authored content.
- Keep at least the Arabic (`welcome-ar.md`) and English (`welcome-en.md`)
  example documents working in `resources/samples/`; installers copy them into
  an `examples` folder beside the executable and `--sample ar|en` loads them
  from there. They are not compiled into `resources.qrc` and are never the
  automatic startup document.
- In Arabic (and any RTL document):
  - Apply RTL to the editor and preview panes only; keep the chrome, toolbar,
    menus and dialogs fixed LTR. Changing the editor direction must never
    change the preview or the rest of the application; the preview direction
    is automatic and has no manual toggle.
  - Detect preview direction per paragraph/block: an RTL paragraph is
    right-aligned and an LTR paragraph is left-aligned even when both appear in
    the same document; list items, quotes, and tables keep their own direction.
  - Right-align RTL prose, headings, list markers, quote bars and table
    columns inside a right-to-left block.
  - Keep code spans and entire code blocks **left-to-right and left-aligned**
    in both panes, even when code contains Arabic comments or strings or sits
    inside an RTL editor paragraph.
  - Use Vazirmatn for Arabic prose; never italicise or letterspace Arabic
    script as a styling gimmick.

### Asset rules

- All fonts, icons and logos are compiled into the binary via `resources.qrc`
  so Eddora works offline. Example Markdown documents in `resources/samples/`
  are not compiled into `resources.qrc`; packaging installs them to `examples`
  beside the executable (Windows/macOS/AppImage staging and CMake install for
  Flatpak/Unix).
- Preserve third-party license files with the corresponding assets:
  `resources/fonts/*-OFL.txt` for fonts and `resources/icons/LICENSE` for
  Lucide icons.
- Regenerate curated screenshots in `docs/screenshots/` when branding, theme,
  layout or sample documents change. Keep local/debug screenshots out of Git.

## Code and architecture map

```text
src/main.cpp              Entry point, font loading, Basic style, CLI, QML engine
src/appcontroller.*       Persisted preferences, clipboard, safe URL opening
src/documentcontroller.*  Multi-tab document state, file I/O, recents, stats, auto-RTL
src/documentexporter.*    Self-contained HTML and PDF export builder
src/markdownediting.*     List Enter continuation, task toggle and find/replace matching
src/markdownparser.*      Markdown blocks, safe inline HTML, code highlighting
src/mermaidrenderer.*     Offline Mermaid-to-SVG renderer on QJSEngine
src/markdownhighlighter.* Editor QSyntaxHighlighter, merged formats and spell underlines
src/editorbridge.*        Attaches highlighter, text direction, spell-check count,
                          spelling info/replacements and language list to the TextArea
src/spellchecker.*        Spell orchestration, script/language detection, suggestions, fallback lists
src/spellbackend.*        Native OS spell backend (Windows ISpellChecker, Linux Enchant)
src/spellbackend_mac.mm   macOS NSSpellChecker backend
qml/Main.qml              Frameless window, header, tabs, workspace, dialogs
qml/DocumentTabs.qml      Document tab strip (active/dirty indicators, close, new tab)
qml/Theme.qml             Nordic palettes, preview-paper tokens, font names
qml/EditorPane.qml        Source editor, LTR formatting bar, direction switch,
                          formatting commands, find panel
qml/HistoryDialog.qml     Edit history timeline, revision preview and restore
qml/PreviewPane.qml       Live preview, collapsed headings, scroll sync and debounced parser scheduling
qml/BlockView.qml         Recursive per-block direction rendering (collapsible headings, lists, quotes)
qml/NordicRule.qml        Gold diamond divider used beneath H1 headings
qml/CodeBlock.qml         Forced-LTR code block card with copy action
qml/MermaidBlock.qml      Mermaid diagram card, copy action and error fallback
qml/TableBlock.qml        GFM table renderer
qml/AppToolTip.qml        Centred themed tooltip with bottom-edge flipping
qml/{Icon,IconButton,WindowButton,AppButton,AppScrollBar,Segmented,MenuRow}.qml
tests/tst_markdown.cpp    Qt Test coverage for parser, preferences and document controller
resources/fonts/          Vazirmatn, Cormorant Garamond, JetBrains Mono + OFL
resources/icons/          Eddora SVG/PNG/ICO/ICNS logos + Windows RC + Lucide + Mimora
resources/dictionaries/   Offline English/Arabic word lists + third-party licenses
resources/samples/        Example Markdown files installed to examples/ beside the executable (not in qrc)
resources/vendor/         Bundled Mermaid JS renderer + third-party licenses
packaging/windows/        eddora.iss Inno Setup installer definition
packaging/linux/          dev.mimora.eddora.desktop + launcher PNG for AppImage
packaging/flatpak/        dev.mimora.eddora.metainfo.xml for AppStream
dev.mimora.eddora.yml     Flatpak manifest on org.kde.Sdk//6.9
site/                     Static landing page for https://eddora.mimora.dev
.github/workflows/        tests.yml (dev/PR/release tests), release.yml (tag packaging),
                          release-retry.yml, pages.yml and pages-retry.yml
docs/mimora-agents-template.md  Shared Mimora Team app AGENTS.md baseline
docs/screenshots/         Curated release screenshots
docs/landing-preview/     Desktop and mobile preview captures of site/
```

Implementation guardrails:

- Keep the frameless `Window` rooted in `qml/Main.qml`; caption buttons stay on
  the physical top-right so native window conventions remain familiar.
- The preview is rendered from parser block maps by QML components, not by
  injecting raw Markdown HTML into a `Text` element. Raw HTML in Markdown must
  stay escaped; link schemes must stay allow-listed.
- `Theme.editorRtl` drives editor `LayoutMirroring` through
  `App.editorDirectionMode` (default `auto`). `Theme.previewRtl` remains the
  document-level fallback (`Doc.autoRtl`) for the preview empty state; there is
  no preview direction button or preview direction preference. Window chrome,
  menus and dialogs do not mirror. The editor `TextArea` opts out of
  `LayoutMirroring` and uses explicit alignment, while `EditorBridge` sets the
  document `QTextOption` direction, applies explicit direction and alignment
  block formats to every paragraph when direction changes, and overrides
  fenced code block lines to LTR/left-aligned block formats. The parser inserts an `rtl` flag on each block/item from its
  first strong directional letter; `PreviewPane` does not mirror the whole
  document, and each `BlockView`/list row enables `LayoutMirroring` from that
  block's own direction. Preview body text relies on Qt's mirrored alignment
  (`Text.AlignLeft` becomes visually right-aligned in RTL); code and table
  cells explicitly disable mirroring where literal LTR or left/right semantics
  are required. The Write pane formatting bar (`formatBar`, `formatFlick` and
  `formatRow`) explicitly opts out of `LayoutMirroring` including child
  inheritance so its controls, order, alignment and horizontal scrolling stay
  LTR in RTL documents.
- Fenced `mermaid` blocks render offline through the bundled
  `resources/vendor/mermaid-renderer.js` on QJSEngine; `MermaidRenderer` strips
  web-font imports and CSS variables, inlines Nordic paper colors and emits
  self-contained SVG. The diagram card stays LTR and falls back to the source
  with an error message when rendering fails. Keep vendor licenses and
  `resources/vendor/README.md` current; never load a CDN or external renderer.
- Scroll sync is stored as `App.syncScroll`. Both pane headers expose the same
  toggle; scrolling either pane emits `userScrolled()` and the other pane
  applies the same normalized `scrollRatio()` via `setScrollRatio()`, with an
  applying guard to prevent feedback loops.
- The title-bar menu is grouped into Document, Export and Help with recent
  documents in a second-level submenu (per-file removal and clear-all); do not
  re-add Close tab, Find and replace, theme switching or a Community section.
  Community links (GitHub Discussions, bug report, feature request) live at the
  bottom of the About dialog and open through `App.openUrl`;
  `AppController::diagnosticsText()` backs **Copy diagnostics** (About footer)
  and must only include version, OS, architecture, Qt, theme, view mode and
  editor direction — never document content, file paths, recent files or
  hostnames. The About dialog keeps its body scrollable with the Copy
  diagnostics / Close row pinned so it fits at the minimum window height.
- All custom tooltips use `AppToolTip` so they remain centred on their trigger
  control and flip above near the bottom of the window. `AppController`
  persists window width, height and maximized state via `windowState()` and
  `saveWindowState()`; QML restores and updates them around normal window
  events and close. While `modalBlocking` is true (brand menu open or an
  overlay dialog shown), `DocumentTabs` and `workspaceArea` are disabled so
  wheel and keyboard events cannot leak to the editor or preview behind the
  menu/dialog.
- Reading mode hides the editor, releases its focus and sets it read-only so
  keyboard input or paste cannot modify the document. The editor's
  `MarkdownHighlighter` keeps Markdown markers visible while visualizing
  heading hierarchy, bold/italic/strikethrough, inline code, links and dark
  Nordic code blocks in Write and Split modes.
- `DocumentExporter` reuses `MarkdownParser` block/inline HTML so exported HTML
  and PDF match the preview's safe links, LTR code, Mermaid diagrams and
  per-block direction. HTML export is a single file with inline paper CSS,
  inline Mermaid SVG and local images embedded as base64 data URIs; PDF export
  uses `QTextDocument`/`QPdfWriter` with A4 pages, bundled fonts, rendered SVG
  diagram images and embedded image resources.
- Editor list behavior lives in `MarkdownEditing` under `src/markdownediting.*`
  and is exposed through `EditorBridge` to `EditorPane`: Enter continues
  non-empty bullet/numbered/task items at the same indentation, while Enter on
  an empty item clears the marker. Preview task checkboxes carry absolute source
  line numbers from `MarkdownParser` and call back through `Main.toggleTaskLine`
  to update the matching Markdown line. Keep UI text and formatting placeholders
  English-only. The formatting bar at the top of the Write pane includes H1-H4
  headings, a table-layout insertion button, edit history, spell-check toggle,
  language picker and undo/redo, and stays explicitly LTR in RTL documents.
  `EditorBridge` clears the undo history after loading a document so
  programmatic code-block block formats do not appear as user undo steps. The
  editor `TextArea` height used by the ScrollView includes `topPadding +
  contentHeight + bottomPadding` because `TextEdit.contentHeight` excludes the
  padding offsets; without that the final wrapped lines at the bottom of long
  documents could not scroll fully into view.
- Find and replace logic lives in `MarkdownEditing::findMatches` and is exposed
  through `EditorBridge::findMatches`; `EditorBridge::applyReplacements` applies
  replacements in one `QTextCursor` edit block. The find panel in `EditorPane`
  keeps its input fields and options English-only, highlights the active match
  through the editor selection without marking the document dirty, and is
  available through `Ctrl+F` / `Ctrl+H` (not duplicated in the title-bar menu).
- Spell checking lives in `SpellChecker` (`src/spellchecker.*`) with
  `SpellNative` (`src/spellbackend.cpp` / `src/spellbackend_mac.mm`) wrapping
  the operating system's spell-check service and bundled
  `resources/dictionaries/en.txt` (Unlicense) and `ar.txt` (Hunspell Arabic
  tri-license) as fallback. Keep their license files in
  `resources/dictionaries/` and compiled via `resources.qrc`. Never fetch a
  dictionary or call a network spell service. Auto-detection filters candidate
  languages by script, scores block words against each candidate, remembers a
  per-script choice and respects the persisted manual override
  `App.spellLanguage`. `MarkdownHighlighter` merges spell underline formats
  with syntax formats and skips fenced code, inline code, link URLs and HTML
  tags/autolinks. `EditorBridge` exposes `spellingCount`, `spellLanguages`,
  `spellingInfoAt`, `replaceTextRange`, `ignoreSpellingWord` and
  `addSpellingWord`; the status bar shows the count, the formatting bar has
  spell-check and language popups, and clicking/right-clicking a flagged word
  opens suggestions with Ignore once and Add to dictionary (personal words
  persist in QSettings `spellPersonalWords`). The bundled sample documents
  must stay free of spelling flags. Set `EDDORA_FORCE_BUILTIN_SPELL=1` to skip
  native OS spell services and use the bundled dictionaries; the macOS CI test
  job sets it because `NSSpellServer` can time out on headless runners.
- Edit history lives in `DocumentController`: per-tab bounded snapshots,
  debounced auto snapshots after edits, save/open/initial/restore snapshots,
  line diff stats via LCS, non-destructive restore (`restoreHistoryRevision`
  records a new restore revision and emits `textLoaded`), manual snapshots and
  `historyText(id)`. File-backed history is persisted as JSON under the app
  data `history/` folder keyed by a SHA-256 hash of the document path
  (`%APPDATA%\Eddora\Eddora\history` on Windows,
  `~/.local/share/Eddora/Eddora/history` on Linux,
  `~/Library/Application Support/Eddora/Eddora/history` on macOS); untitled
  tabs keep history in memory. Tests redirect it via `EDDORA_TEST_SETTINGS` so
  real user data is untouched. The dialog is `qml/HistoryDialog.qml`, opened
  from the formatting bar clock button or `Ctrl+Shift+G`; keep item text
  English-only.
- Document sessions persist open tabs (`DocumentController::saveSession` on
  app exit, `restoreSession` at startup) with unsaved drafts and active tab;
  clean file tabs reload from disk. Skip session saving in screenshot utility
  runs, and skip restoring when `--sample` selects an example or a positional
  file is passed to a screenshot run.
- QSettings uses organization/application name `Eddora`; test runs must set
  `EDDORA_TEST_SETTINGS` (temporary INI) so they never touch real user
  preferences. Spell-check language/toggle preferences and the personal
  spelling dictionary (`spellPersonalWords`) use QSettings too. Spell-check
  fallback dictionaries are compiled into `resources.qrc`; file-backed
  edit-history files use `EDDORA_TEST_SETTINGS`'s directory for tests and the
  app data `history/` folder in normal runs. Example docs are not in
  `resources.qrc`; `--sample ar|en` reads `examples/welcome-ar.md` or
  `examples/welcome-en.md` beside the executable.
- When renaming the target or module, update `CMakeLists.txt`, `src/main.cpp`,
  `README.md`, `AGENTS.md`, tests, resources and the deploy/test commands in
  one feature branch. `build/` is disposable and may be regenerated.
- Keep the version in sync across `CMakeLists.txt`, `src/main.cpp`,
  `resources/icons/eddora.rc` (four-part numeric Windows version),
  `packaging/windows/eddora.iss` defaults and the AppStream release entry when
  preparing a release.
- Never hand-edit binary icons; regenerate the PNGs/ICO/ICNS from
  `resources/icons/eddora-icon-*.svg`. `eddora.rc` must stay referenced on
  Windows so `eddora.exe` carries the icon, Mimora VERSIONINFO and copyright.

## Release automation and landing page

- `.github/workflows/tests.yml` runs the Qt Test suite on Linux, Windows and
  macOS on pushes to `dev`, pull requests and manual dispatch. `release.yml`
  calls it as the `tests` job; every packaging job needs that job and the
  publish job waits for both, so a failing platform test blocks a release.
- `.github/workflows/release.yml` runs on `v*` tags (and manual dispatch) and
  publishes the Windows installer (`Eddora-<version>-windows-x64-setup.exe`),
  macOS arm64/x64 DMGs, Linux AppImage and Flatpak bundle plus
  `SHA256SUMS.txt`. Keep the workflow YAML valid and its artifact names in sync
  with `site/` download suffixes and README. Staging copies
  `resources/samples/*.md` into an `examples` folder beside the executable
  (Windows/AppImage/macOS bundle) and CMake installs it for Flatpak/Unix; keep
  that staging in sync when moving the executable.
- `.github/workflows/release-retry.yml` reruns failed jobs of a failed `Release`
  run while its attempt count is below three, covering transient GitHub-hosted
  runner failures. Keep macOS builds on `macos-15-intel` and cross-build the
  arm64 slice with `CMAKE_OSX_ARCHITECTURES=arm64` from Qt's universal macOS
  package; do not move the arm64 job back to a `macos-15` arm64 runner.
- `.github/workflows/pages-retry.yml` reruns failed jobs of a failed
  `Deploy landing page` run while its attempt count is below three, covering
  transient Pages or artifact API failures.
- `.github/workflows/pages.yml` deploys `site/` to GitHub Pages. The canonical
  URL is `https://eddora.mimora.dev` (`site/CNAME`); repository Pages settings
  must use GitHub Actions as the source, with `eddora` CNAME-pointed to
  `mimora-team.github.io` at the DNS provider.
- The landing page is dependency-free static HTML/CSS/JS. Its editorial identity
  leads with the tagline `Write your own saga.` and uses generic RTL/LTR wording;
  do not restore the old app tagline or language-specific RTL references in
  `site/`. Desktop and mobile preview captures live in `docs/landing-preview/`.
  When app screenshots change, refresh `docs/screenshots/*.png`, the WebP copies
  in `site/assets/screenshots/` and `site/assets/og-image.png`. Keep
  `site/site.webmanifest`, `site/robots.txt`, `site/sitemap.xml` and
  `.nojekyll` committed.
- Download cards in `site/index.html` use `data-asset-suffix` to resolve the
  latest GitHub release via the API; the static fallback links to
  `/releases/latest` must keep working. Mimora wordmarks on the site and in
  the about dialog come from the official
  https://github.com/mimora-team/website repository and must not be redrawn.

## Eddora deviations from shared defaults

- Eddora application code is licensed under **GPL-3.0-or-later** (see
  `LICENSE`) instead of the shared baseline's default proprietary notice,
  while the Eddora name, logo, icons and visual identity remain Mimora Team
  brand assets governed by `TRADEMARK.md`. This supports open-source
  distribution and community contributions; Mimora Team remains the copyright
  holder and brand owner.
