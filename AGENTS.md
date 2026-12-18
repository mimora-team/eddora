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

**Eddora** is a Markdown editor for desktop and Android built with **Qt 6 and
QML**, with first-class right-to-left (RTL) writing support. Its brand promise
is `WRITE • ORGANIZE • EXPLORE`: a calm Nordic interface with an ivory-paper
preview, deep Nordic blue surfaces and restrained rune-gold details.

Core capabilities:

- Live Markdown preview: headings, paragraphs, emphasis, links, block quotes,
  nested lists, task lists, GFM tables, images, rules and code blocks.
- Code blocks are **always LTR** (left-to-right) and left-aligned, even inside
  an RTL document.
- RTL support: manual `Auto`, `RTL` and `LTR` direction for the editor pane;
  the preview detects direction per paragraph/block automatically and cannot be
  switched manually; the surrounding chrome, menus and dialogs stay fixed LTR;
  Vazirmatn for UI and RTL prose; Arabic is the reference RTL language for
  samples, docs and screenshots. Editor-pane code blocks are always LTR and
  left-aligned, even inside RTL paragraphs.
- Dark and light themes with persisted preferences, plus persisted window size,
  maximized state and scroll-sync toggle.
- Desktop features: file open/save/save as, recents, unsaved-changes guard,
  drag and drop, formatting toolbar (including H3/H4 and table insertion),
  shortcuts, zoom, wrap toggle, aligned tooltips, scroll-synchronized editor
  and preview panes, and a draggable editor/preview splitter.
- Android package: an arm64-v8a APK built from the same QML app with a compact
  touch layout, stacked split view, safe-area margins, Android Storage Access
  Framework `content://` file support, native launcher icons and a native
  window on Android instead of the frameless desktop caption buttons.

## Git workflow (mandatory)

### Branch model

- **`main` is release-only.**
  - Never develop, refactor, rename, format or “quickly fix” directly on `main`.
  - `main` advances only when a release is actually being prepared: merge the
    tested `dev` branch into `main` with `--no-ff`, then create an annotated
    release tag (`vX.Y.Z`).
  - Do not merge feature branches directly into `main`.
- **`dev` is the integration and working branch.**
  - Every feature, fix and documentation task starts from up-to-date `dev` and
    is merged back into `dev`.
  - `dev` must build and pass its tests after every feature merge.
  - Leave the checkout on `dev` when a task is finished.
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

# 5. Integrate back into dev with a true merge commit
git switch dev
git merge --no-ff feature/<name> -m "Merge feature/<name> into dev"

# 6. Re-run verification on the merge result and push dev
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
   suite covers Markdown parsing, LTR code output, RTL detection and file
   round-trips. On headless Linux runners set `QT_QPA_PLATFORM=offscreen` so
   the Qt platform plugin does not require an X server.
3. **Smoke-test the running UI** when QML, theme, fonts, icons or samples
   changed. Use the built-in screenshot hook and inspect the resulting PNG:
   ```powershell
   .\build\eddora.exe --sample ar --theme dark --view split --size 1360x860 `
     --screenshot <temp-path>\shot.png
   ```
   Stderr must be empty. The `--eval "<qml expression>"` hook can capture
   states such as `openBrandMenu()`, `aboutOpen=true`, or a dirty-document
   confirm dialog.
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
  preserve the third-party license notices listed in `LICENSE`.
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

### RTL language for samples, docs and screenshots

- **Arabic is the reference RTL language** for bundled RTL samples, README
  examples, release screenshots and visual QA. Do not use Persian text or
  Persian-specific letters in RTL screenshots.
- Keep at least the Arabic (`welcome-ar.md`) and English (`welcome-en.md`)
  sample documents working; `--sample ar|en` selects them.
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
  so Eddora works offline.
- Preserve third-party license files with the corresponding assets:
  `resources/fonts/*-OFL.txt` for fonts and `resources/icons/LICENSE` for
  Lucide icons.
- Regenerate curated screenshots in `docs/screenshots/` when branding, theme,
  layout or sample documents change. Keep local/debug screenshots out of Git.

## Code and architecture map

```text
src/main.cpp              Entry point, font loading, Basic style, CLI, QML engine
src/appcontroller.*       Persisted preferences, clipboard, safe URL opening
src/documentcontroller.*  Document state, file I/O, recents, stats, auto-RTL
src/markdownparser.*      Markdown blocks, safe inline HTML, code highlighting
src/markdownhighlighter.* Editor QSyntaxHighlighter
src/editorbridge.*        Attaches highlighter and text direction to the TextArea
qml/Main.qml              Frameless window, header, toolbar, workspace, dialogs
qml/Theme.qml             Nordic palettes, preview-paper tokens, font names
qml/EditorPane.qml        Source editor and formatting commands
qml/PreviewPane.qml       Live preview, scroll sync and debounced parser scheduling
qml/BlockView.qml         Recursive per-block direction rendering (headings, lists, quotes)
qml/NordicRule.qml        Gold diamond divider used beneath H1 headings
qml/CodeBlock.qml         Forced-LTR code block card with copy action
qml/TableBlock.qml        GFM table renderer
qml/AppToolTip.qml        Centred themed tooltip with bottom-edge flipping
qml/{Icon,IconButton,WindowButton,AppButton,AppScrollBar,Segmented,MenuRow}.qml
tests/tst_markdown.cpp    Qt Test coverage for parser, preferences and document controller
resources/fonts/          Vazirmatn, Cormorant Garamond, JetBrains Mono + OFL
resources/icons/          Eddora SVG/PNG/ICO/ICNS logos + Windows RC + Lucide + Mimora
resources/samples/        welcome-ar.md and welcome-en.md
packaging/android/        AndroidManifest.xml, strings, FileProvider paths and mipmap launcher icons
packaging/windows/        eddora.iss Inno Setup installer definition
packaging/linux/          dev.mimora.eddora.desktop + launcher PNG for AppImage
packaging/flatpak/        dev.mimora.eddora.metainfo.xml for AppStream
dev.mimora.eddora.yml     Flatpak manifest on org.kde.Sdk//6.9
site/                     Static landing page for https://eddora.mimora.dev
.github/workflows/        release.yml (tag packaging), release-retry.yml, pages.yml and pages-retry.yml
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
  are required.
- Scroll sync is stored as `App.syncScroll`. Both pane headers expose the same
  toggle; scrolling either pane emits `userScrolled()` and the other pane
  applies the same normalized `scrollRatio()` via `setScrollRatio()`, with an
  applying guard to prevent feedback loops.
- All custom tooltips use `AppToolTip` so they remain centred on their trigger
  control and flip above near the bottom of the window. `AppController`
  persists window width, height and maximized state via `windowState()` and
  `saveWindowState()`; QML restores and updates them around normal window
  events and close.
- Reading mode hides the editor, releases its focus and sets it read-only so
  keyboard input or paste cannot modify the document. The editor's
  `MarkdownHighlighter` keeps Markdown markers visible while visualizing
  heading hierarchy, bold/italic/strikethrough, inline code, links and dark
  Nordic code blocks in Write and Split modes.
- Editor formatting commands must keep the Markdown source portable and use
  Arabic placeholders when the editor direction is RTL. The toolbar includes
  H1-H4 headings and a table-layout insertion button. `EditorBridge` clears the
  undo history after loading a document so programmatic code-block block
  formats do not appear as user undo steps.
- QSettings uses organization/application name `Eddora`; test runs must set
  `EDDORA_TEST_SETTINGS` (temporary INI) so they never touch real user
  preferences.
- Android packaging lives in `packaging/android/` and is wired in
  `CMakeLists.txt` under `if(ANDROID)` via `QT_ANDROID_PACKAGE_SOURCE_DIR` and
  `QT_ANDROID_PACKAGE_NAME` (`dev.mimora.eddora`). Keep the app icon mipmaps
  regenerated from `resources/icons/eddora-icon-dark.svg`, keep the manifest's
  version placeholders, and keep the main desktop-only Linux install rules and
  Qt Test target excluded from Android builds.
- Android UI: `Main.qml` uses `Qt.platform.os === "android"` for native window
  chrome and `width < 900` for the compact touch layout (brand-only header,
  flickable formatting toolbar, vertically stacked Split view). Keep
  `App.safeArea*` margins applied to the root shell. On Android do not use
  frameless caption buttons or `startSystemMove`/`startSystemResize`.
- Android file I/O: `DocumentController` must preserve non-file URIs such as
  Storage Access Framework `content://` paths (no `QDir::cleanPath` on them),
  read/write them through `QFile`, and use the URI for save suggestions and
  recent files rather than converting to a local path.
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

- `.github/workflows/release.yml` runs on `v*` tags (and manual dispatch) and
  publishes the Windows installer (`Eddora-<version>-windows-x64-setup.exe`),
  macOS arm64/x64 DMGs, Linux AppImage and Flatpak bundle, Android arm64-v8a
  APK (`Eddora-<version>-android-arm64-v8a.apk`) plus `SHA256SUMS.txt`. Keep
  the workflow YAML valid and its artifact names in sync with `site/` download
  suffixes and README. The Android job uses Qt 6.9.3 `android_arm64_v8a`, JDK
  17, Android SDK 35/build-tools 35.0.1 and NDK 27.2.12479018; it builds a
  debug-signed APK unless the `ANDROID_KEYSTORE_*` secrets are configured, in
  which case it sets `QT_ANDROID_SIGN_APK=ON` and builds release-signed.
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

- None. Eddora follows the shared baseline; the sections above record the
  product-specific implementation. Add an entry here if a later product
  decision adapts or omits a strong default, with the reason.
