# Eddora

**WRITE • ORGANIZE • EXPLORE**

Eddora is a calm Markdown editor for desktop and Android built with **Qt 6 and QML**, shaped by Nordic clarity: deep Nordic-blue surfaces, an ivory-paper preview and restrained rune-gold details. It is designed from the start for right-to-left writing, using **Arabic** as the reference RTL language.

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

- **First-class RTL support**
  - A clickable **RTL** / **LTR** pill in the editor header switches only the editor pane direction without changing the rest of the application. The preview always follows the document's automatically detected direction and is not manually overridable.
  - Preview direction is detected per block/paragraph from its first strong directional letter, so an Arabic heading or paragraph can render right-to-left next to an English paragraph or list item in the same document. Lists, quotes, and tables follow their own detected direction while code blocks stay left-to-right.
  - RTL editor paragraphs are right-aligned and LTR editor paragraphs are left-aligned; `EditorBridge` applies the chosen base direction and alignment to every paragraph block as well as the document default so sentence direction, punctuation placement, and cursor movement follow the selected mode immediately.
  - Only the editor and preview panes follow the document direction; the surrounding window chrome, toolbar, menus, and dialogs stay fixed and readable.
  - Code blocks stay left-to-right and left-aligned in both panes, including inside a right-to-left editor pane.
- **Arabic-first RTL samples and typography**
  - Vazirmatn (Regular through ExtraBold) is bundled for the UI and RTL prose, so Arabic and Persian typography is available offline.
  - The bundled RTL sample (`--sample ar`) is written in Modern Standard Arabic and is the default welcome document.
  - Cormorant Garamond (Regular through Bold) drives the Eddora wordmark and display headings in LTR previews; JetBrains Mono is bundled for code.
- **Code blocks that remain LTR**
  - In the preview, every fenced or indented code block is forced left-to-right and left-aligned with its own horizontal scroll area, even when its comments and strings are Arabic.
  - Fenced code blocks get lightweight syntax highlighting for common languages (QML, C-family, Python, JavaScript/TypeScript, JSON, YAML, Bash, SQL, HTML/XML, CSS, and more) and a click-to-copy button.
- **Live preview**
  - Headings, paragraphs, emphasis, strikethrough, inline code, links, nested block quotes, ordered/unordered/task lists, horizontal rules, GFM pipe tables, standalone images, and fenced/indented code.
  - Reading mode is view-only: the editor is hidden, unfocused, and read-only so typing cannot alter the document while reading.
  - Links are restricted to safe schemes (`http`, `https`, `mailto`, `ftp`, `tel`); raw HTML in Markdown is escaped.
- **Nordic dark and light themes**
  - Two complete hand-tuned palettes with persisted preferences; the preview always uses the ivory-paper tokens.
- **A comfortable editor**
  - Live Markdown styling in both Write and Split modes: Markdown markers stay visible while headings scale to their preview hierarchy, bold/italic/strikethrough render inline, links and inline code are styled, and fenced code blocks appear on dark Nordic code cards.
  - Formatting toolbar with Bold, Italic, Strikethrough, Inline code, Code block, Quote, Heading 1/2/3/4, Bulleted/Numbered/Task list, Link, Insert table, Undo, and Redo.
  - Optional line wrapping, draggable split handle, zoomable text size, and a status bar with line/column, word count, and character count.
  - Toggleable scroll sync in the editor and preview headers keeps both panes at the same relative scroll position while you scroll either one; the preference is remembered between sessions.
  - Reliable editor and preview scrollbars: the editor's themed bars track the full viewport height, and the preview scrolls through a dedicated vertical Flickable with a draggable bar.
  - Tooltips are aligned to the centre of their controls and flip above controls near the bottom edge.
- **Desktop integration**
  - Frameless window with custom caption buttons, edge resizing, drag-to-move, and double-click to maximize. Window size and maximized state are remembered between sessions.
  - Open, save, save as, recent files, drag-and-drop a Markdown file onto the window, and an unsaved-changes guard with Save / Don't save / Cancel. The bundled Arabic and English samples remain available from the `--sample` command-line option.
  - Everything works offline; fonts, icons, logos, and samples are compiled into the executable.
- **Android package**
  - The same Qt Quick app packages as an arm64-v8a APK with a native launcher icon, `dev.mimora.eddora` application id, and Android manifest/FileProvider resources under `packaging/android/`.
  - On phones the header and toolbar adapt to touch widths, the formatting toolbar scrolls horizontally, and Split view stacks the editor above the preview with a horizontal drag handle. Safe-area insets keep content clear of system bars on modern Android.
  - The file picker reads and writes Storage Access Framework `content://` documents as well as local files, and the editor/preview, RTL, themes, and always-LTR code blocks behave the same as on desktop.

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

More screenshots (about dialog, unsaved-changes dialog) are in [`docs/screenshots`](docs/screenshots).

## Building

Requirements:

- Qt **6.5 or newer** with `Core`, `Gui`, `Quick`, `QuickControls2`, `Svg`, and `Test` development modules; `QtQuick.Dialogs` and `QtQuick.Effects` are loaded from the Qt installation at runtime.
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

### Android package

Requirements: Qt 6.9 for Android (`android_arm64_v8a`), JDK 17, Android SDK platform 35, build-tools 35.0.1, and NDK 27.2.12479018 (NDK 26.1 is also supported by Qt 6.9). The CMake target uses `packaging/android` as its package source overlay, sets the application id `dev.mimora.eddora`, and derives the Android version code from the project version.

```bash
export ANDROID_SDK_ROOT="$HOME/Android/Sdk"
export ANDROID_NDK_ROOT="$ANDROID_SDK_ROOT/ndk/27.2.12479018"
"$QT_ROOT_DIR/bin/qt-cmake" -S . -B build-android -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DANDROID_SDK_ROOT="$ANDROID_SDK_ROOT" \
  -DANDROID_NDK_ROOT="$ANDROID_NDK_ROOT"
cmake --build build-android --target apk
# Output: build-android/android-build/eddora.apk
```

By default the CMake `release` deployment type produces an APK ready for release signing. To sign it, pass `-DQT_ANDROID_SIGN_APK=ON` and provide `QT_ANDROID_KEYSTORE_PATH`, `QT_ANDROID_KEYSTORE_ALIAS`, `QT_ANDROID_KEYSTORE_STORE_PASS`, and `QT_ANDROID_KEYSTORE_KEY_PASS`. Without a keystore, configure with `-DQT_ANDROID_DEPLOYMENT_TYPE=Debug` to produce an installable debug-signed APK. The release workflow does this automatically and switches to release signing when the `ANDROID_KEYSTORE_*` repository secrets are present.

### Tests

```bash
ctest --test-dir build --output-on-failure
```

The Qt Test suite covers Markdown block/inline parsing, HTML escaping, URL sanitization, code-block LTR output and syntax highlighting, lists/task lists, nested quotes, tables, image URL resolution, document statistics, auto direction detection, per-block paragraph direction detection, editor direction persistence, scroll-sync persistence, window-state persistence, Arabic and English sample loading, and save/load round-trips. Test runs use a temporary settings file (`EDDORA_TEST_SETTINGS`) and never touch your real preferences.

## Command line

```text
eddora [file]
  --sample ar|en       Load the bundled Arabic or English sample
  --theme dark|light   Start with a specific theme
  --direction auto|rtl|ltr   Override editor pane direction
  --view edit|split|preview
  --size WxH           Initial window size, e.g. 1360x860
  --screenshot path    Render the window to a PNG and exit (handy for docs/CI)
  --eval "<expr>"      Evaluate a QML expression on the main window after startup
                       (developer utility; combine with --screenshot to capture a state)
```

For example, this captures the opened title-bar menu with the Arabic sample:

```bash
./build/eddora --sample ar --theme dark --eval "openBrandMenu()" --screenshot menu.png
```

## Keyboard shortcuts

| Action | Shortcut |
| :--- | :--- |
| New document | `Ctrl+N` |
| Open file | `Ctrl+O` |
| Save / Save as | `Ctrl+S` / `Ctrl+Shift+S` |
| Quit | `Ctrl+Q` |
| Bold | `Ctrl+B` |
| Italic | `Ctrl+I` |
| Link | `Ctrl+K` |
| Inline code | `Ctrl+E` |
| Code block | `Ctrl+Shift+E` |
| Write / Split / Read view | `Ctrl+1` / `Ctrl+2` / `Ctrl+3` |
| Cycle active pane direction | `Ctrl+Shift+X` |
| Toggle theme | `Ctrl+Shift+D` |
| Larger / smaller / reset text | `Ctrl+=` / `Ctrl+-` / `Ctrl+0` |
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

| الميزة | الحالة |
| :--- | :---: |
| من اليمين إلى اليسار | ✅ |
````

## Project layout

```text
AGENTS.md                  Contributor and agent guide (Git workflow + brand rules)
CHANGELOG.md               Release history and change notes
CMakeLists.txt
LICENSE                    Copyright (c) 2026 Mimora Team. All rights reserved.
src/
  main.cpp                 App bootstrap, font loading, window icon, CLI, QML engine
  appcontroller.*          Persisted preferences, clipboard, URL opening
  documentcontroller.*     Document state, file I/O, recents, stats, auto-RTL
  markdownparser.*         Markdown block/inline parser + code syntax highlighter
  markdownhighlighter.*    Editor QSyntaxHighlighter
  editorbridge.*           Attaches the highlighter and direction to the QML TextArea
qml/
  Main.qml                 Frameless window, header, toolbar, workspace, dialogs
  Theme.qml                Nordic light/dark palettes, paper and code tokens
  EditorPane.qml           Source editor, direction switch and formatting commands
  PreviewPane.qml          Live preview host and vertical Flickable scrolling
  BlockView.qml            Renders parsed blocks (recursive block quotes)
  NordicRule.qml           Gold diamond H1 ornament
  CodeBlock.qml            Always-LTR code block with copy button
  TableBlock.qml           GFM table renderer
  Icon.qml, IconButton.qml, WindowButton.qml, AppButton.qml,
  AppScrollBar.qml, Segmented.qml, MenuRow.qml, AppToolTip.qml
tests/
  tst_markdown.cpp         Qt Test suite
resources/
  fonts/                   Vazirmatn, Cormorant Garamond, JetBrains Mono + OFL
  icons/                   Eddora logo/ico/icns/png + Windows RC + Lucide + Mimora
  samples/                 welcome-ar.md and welcome-en.md
packaging/
  android/                 AndroidManifest, resources and launcher mipmaps
  windows/eddora.iss       Inno Setup installer definition
  linux/                   Desktop entry and launcher icon
  flatpak/                 AppStream metainfo
dev.mimora.eddora.yml      Flatpak manifest (org.kde.Sdk//6.9)
site/                      Static landing page for https://eddora.mimora.dev
.github/workflows/
  release.yml              Tag-triggered Windows/macOS/Linux/Android release pipeline
  release-retry.yml        Retries failed release jobs when hosted runners are busy
  pages.yml                GitHub Pages deployment for site/
  pages-retry.yml          Retries failed landing-page deployments
docs/
  Eddora Nordic App Branding Board.png
  mimora-agents-template.md Reusable Mimora Team app AGENTS.md baseline
  screenshots/             Curated release screenshots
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
| Android (arm64-v8a) | `Eddora-<version>-android-arm64-v8a.apk` |
| Checksums | `SHA256SUMS.txt` |

- **Windows:** `windeployqt --compiler-runtime` stages the Qt runtime, then `packaging/windows/eddora.iss` creates a per-user-capable installer with Start Menu/optional desktop shortcuts, license page and Eddora setup icon. `eddora.exe` embeds the multi-size `resources/icons/eddora.ico` and Mimora Team VERSIONINFO from `resources/icons/eddora.rc`.
- **macOS:** the app bundle is built as `Eddora.app` with `eddora.icns`, deployed with `macdeployqt -qmldir=qml`, ad-hoc signed, and packed into a drag-to-Applications DMG. Both Intel (`x86_64`) and Apple-silicon (`arm64`) slices are cross-built on Intel runners from Qt's universal macOS package, which avoids waiting for constrained GitHub-hosted arm64 runners; tests run on the Intel slice. The app is not notarized unless Apple signing secrets are added. [`.github/workflows/release-retry.yml`](.github/workflows/release-retry.yml) automatically reruns failed release jobs up to three attempts for transient runner issues.
- **Linux AppImage:** built on Ubuntu 22.04 with `linuxdeploy` and `linuxdeploy-plugin-qt`, using `packaging/linux/dev.mimora.eddora.desktop` and its 256px launcher icon.
- **Linux Flatpak:** built from `dev.mimora.eddora.yml` on `org.kde.Sdk//6.9`; the CMake install rules ship the desktop entry, AppStream metainfo, hicolor icons and `LICENSE`.
- **Android:** built on Ubuntu 24.04 with Qt 6.9.3 for Android, JDK 17, Android SDK 35, build-tools 35.0.1 and NDK 27.2.12479018 via `qt-cmake` and the CMake `apk` target. The package overlays Qt's template with `packaging/android/AndroidManifest.xml`, launcher mipmaps and FileProvider paths. The APK is debug-signed unless the `ANDROID_KEYSTORE_BASE64`, `ANDROID_KEYSTORE_ALIAS`, `ANDROID_KEYSTORE_STORE_PASS`, and `ANDROID_KEYSTORE_KEY_PASS` repository secrets are provided, in which case it is release-signed with `QT_ANDROID_SIGN_APK=ON`.
- Installer, DMG and AppImage artifacts are not commercially code-signed; Windows SmartScreen or Gatekeeper may ask for confirmation. Android APKs are installable with "Unknown sources" enabled on the device.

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

## Design notes

- **Parsing:** The C++ parser produces a list of block objects. Inline Markdown is converted to a small, safe subset of rich-text HTML with colors supplied by the palette. The QML preview renders blocks with native items, which allows real rounded code cards, tables, task checkboxes, gold ornaments and mirrored list markers that a single rich-text document could not provide.
- **RTL in the preview:** The parser tags every heading, paragraph, list item, quote, and table with its own `rtl` direction derived from its first strong directional letter. `PreviewPane` does not mirror the whole document; each `BlockView` (and each list row) enables `LayoutMirroring` from its own block direction, while code and table cells explicitly opt out where literal direction or alignment is required. This lets mixed RTL/LTR paragraphs coexist in one preview.
- **Code blocks:** Code HTML gets a left-to-right mark (`U+200E`) at the start of every line, uses non-breaking spaces to preserve indentation, and disables layout mirroring on the code text and its flickable, so no RTL document can flip or right-align it.
- **Ivory paper preview:** Preview tokens live in `Theme.paperPalette`, independent of the dark/light chrome palette, so the document sheet and its typography stay consistent while the surrounding workspace changes theme.
- **Editor highlighting and code blocks:** `EditorBridge` receives the QML `TextArea`'s `QTextDocument` and installs a `QSyntaxHighlighter`. It also applies left-to-right block formatting to fenced code lines so they render LTR and left-aligned even inside an RTL editor paragraph. Formatting commands operate on plain text ranges and keep the Markdown source portable.
- **Pane direction and scrollbars:** the editor-header pill switches `App.editorDirectionMode` between `auto`, `rtl`, and `ltr`; the preview has no direction control and derives each block's direction from the parser output while its empty state follows `Theme.previewRtl = Doc.autoRtl`. `EditorBridge` applies the matching `QTextOption` direction and explicit block-level direction/alignment to every paragraph, and overrides fenced code block lines to LTR/left-aligned block formats; the editor `TextArea` opts out of `LayoutMirroring` and uses explicit left/right alignment. The preview uses a Flickable with explicit `contentHeight`, and the editor's custom `AppScrollBar`s are bound to the full ScrollView viewport. Scroll sync is a persisted `App.syncScroll` preference; scrolling either pane emits `userScrolled()` and the other pane applies the same normalized scroll ratio.
- **Tooltips and window state:** all custom tooltips go through `AppToolTip`, which centres the popup on its control and flips it above when near the bottom of the window. `AppController` persists the last windowed size and maximized state in `QSettings` and restores them on startup.
- **Frameless window:** The title bar uses `startSystemMove`, edges/corners use `startSystemResize`, and caption buttons are custom styled. Caption buttons stay on the physical top-right in RTL, matching desktop conventions. On Android the window uses native platform chrome instead of the frameless caption buttons.
- **Android layout and files:** `Main.qml` detects Android via `Qt.platform.os` and switches to a compact touch layout below 900 px: brand-only header, horizontally flickable formatting toolbar, and vertically stacked Split panes. `AppController` exposes `QWindow::safeAreaMargins()` (Qt 6.9+) as `App.safeArea*` so the shell clears system bars. `DocumentController` preserves `content://` document URIs from Android's Storage Access Framework for reading, saving, suggestions, and recent files instead of reducing them to local paths.

## Copyright and licenses

**Eddora — Copyright © 2026 Mimora Team (https://mimora.dev). All rights reserved.**

Eddora is designed and maintained by [Mimora Team](https://mimora.dev). See [`LICENSE`](LICENSE) for the full copyright notice. Mimora brand assets are taken from the official [Mimora website repository](https://github.com/mimora-team/website) without redrawing.

- **Vazirmatn** by Saber Rastikerdar — SIL Open Font License 1.1. See `resources/fonts/Vazirmatn-OFL.txt`.
- **Cormorant Garamond** by Christian Thalmann — SIL Open Font License 1.1. See `resources/fonts/CormorantGaramond-OFL.txt`.
- **JetBrains Mono** by JetBrains — SIL Open Font License 1.1. See `resources/fonts/JetBrainsMono-OFL.txt`.
- **Lucide icons** — ISC License. See `resources/icons/LICENSE`.
- **Eddora name, logo and Nordic branding** — see `docs/Eddora Nordic App Branding Board.png`.

The fonts, icons and logos are compiled as Qt resources so Eddora does not require network access or system-installed fonts.
