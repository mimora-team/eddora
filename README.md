# Markdower

A focused desktop Markdown editor built with **Qt 6 and QML**, designed from the start for right-to-left writing.

Markdower pairs a clean source editor with a live rendered preview, bundles the [Vazirmatn](https://fonts.google.com/specimen/Vazirmatn) typeface for Persian/Arabic prose, mirrors its entire interface for RTL documents, and keeps code blocks strictly left-to-right.

![Markdower in dark mode, editing a Persian document](docs/screenshots/dark-rtl.png)

*Dark theme, RTL document, split view. The preview and editor swap sides, while the code block stays left-to-right.*

## Highlights

- **First-class RTL support**
  - `Auto`, `RTL`, and `LTR` direction controls. Auto mode picks the direction from the document's letter counts.
  - The chrome, toolbars, editor, preview, menus, and dialogs mirror automatically for RTL.
  - The editor sets the paragraph direction explicitly so cursor movement and selection behave naturally.
  - A visible `RTL` / `LTR` badge in both panes tells you how the document is being rendered.
- **Vazirmatn by default**
  - Vazirmatn (Regular, Medium, SemiBold, Bold, ExtraBold) is bundled and used for the UI and prose in both directions, so Persian typography is always available even offline.
  - JetBrains Mono is bundled for code.
- **Code blocks that remain LTR**
  - In the preview, every fenced or indented code block is rendered left-to-right and left-aligned with its own horizontal scroll area, even when its comments are Persian or Arabic.
  - Fenced code blocks get lightweight syntax highlighting for common languages (QML, C-family, Python, JavaScript/TypeScript, JSON, YAML, Bash, SQL, HTML/XML, CSS, and more) and a one-click **Copy** button.
- **Live preview**
  - Headings, paragraphs, emphasis, strikethrough, inline code, links, block quotes (nested recursively), ordered/unordered/task lists, horizontal rules, GFM pipe tables, standalone images, and fenced/indented code.
  - Links are restricted to safe schemes (`http`, `https`, `mailto`, `ftp`, `tel`); raw HTML in Markdown is escaped.
- **Dark and light themes**
  - Two complete, hand-tuned palettes for the whole application, persisted between sessions.
- **A comfortable editor**
  - Markdown syntax highlighting directly in the source editor via `QSyntaxHighlighter` on the QML `TextArea`'s `QTextDocument`.
  - Formatting toolbar with Bold, Italic, Strikethrough, Inline code, Code block, Quote, Heading 1/2, Bulleted/Numbered/Task list, Link, Undo, and Redo.
  - Optional line wrapping, draggable split handle, zoomable text size, and a status bar with line/column, word count, and character count.
- **Desktop integration**
  - Frameless window with custom caption buttons, edge resizing, drag-to-move, and double-click to maximize.
  - Open, save, save as, recent files, bundled Persian/English samples, drag-and-drop a Markdown file onto the window, and an unsaved-changes guard with Save / Don't save / Cancel.
  - Everything works offline; fonts, icons, and samples are compiled into the executable.

## Screenshots

| Light theme, English document (LTR) | Light theme, Persian document (RTL) |
| :---: | :---: |
| ![Light theme, English document](docs/screenshots/light-ltr.png) | ![Light theme, Persian document](docs/screenshots/light-rtl.png) |

| Code blocks, tables and tasks in RTL | Title-bar menu (mirrored for RTL) |
| :---: | :---: |
| ![Light theme RTL features](docs/screenshots/light-features-rtl.png) | ![Dark RTL menu](docs/screenshots/dark-menu-rtl.png) |

| Dark theme RTL features | Forced RTL while editing English |
| :---: | :---: |
| ![Dark theme RTL features](docs/screenshots/dark-features-rtl.png) | ![English document forced to RTL](docs/screenshots/forced-rtl-english.png) |

More screenshots (about dialog, unsaved-changes dialog) are in [`docs/screenshots`](docs/screenshots).

## Building

Requirements:

- Qt **6.5 or newer** with the `Core`, `Gui`, `Quick`, `QuickControls2`, `QuickDialogs2`, `QuickEffects`, and `Test` modules
- CMake 3.21+
- A C++17 compiler
- For tests: Qt Test (included in Qt 6)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/<toolchain>
cmake --build build
```

Run it:

```bash
./build/markdower                      # Linux
./build/markdower.exe                  # Windows
./build/markdower.app/Contents/MacOS/markdower  # macOS
```

### Windows example (MinGW + Ninja)

```powershell
$env:PATH = "D:\Qt\6.9.3\mingw_64\bin;D:\Qt\Tools\mingw1310_64\bin;D:\Qt\Tools\Ninja;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH="D:/Qt/6.9.3/mingw_64" `
  -DCMAKE_CXX_COMPILER="D:/Qt/Tools/mingw1310_64/bin/g++.exe"
cmake --build build
```

For a standalone Windows folder, run `windeployqt build\markdower.exe` once. With the environment above, the executable also runs directly from the build directory.

### Tests

```bash
ctest --test-dir build --output-on-failure
```

The test suite covers Markdown block/inline parsing, HTML escaping, URL sanitization, code-block LTR output and syntax highlighting, lists/task lists, nested quotes, tables, image URL resolution, document statistics, auto direction detection, and save/load round-trips. Test runs use a temporary settings file and do not touch your real preferences.

## Command line

```text
markdower [file]
  --sample fa|en       Load the bundled Persian or English sample
  --theme dark|light   Start with a specific theme
  --direction auto|rtl|ltr
  --view edit|split|preview
  --size WxH           Initial window size, e.g. 1360x860
  --screenshot path    Render the window to a PNG and exit (handy for docs/CI)
  --eval "<expr>"      Evaluate a QML expression on the main window after startup
                       (developer utility; combine with --screenshot to capture a state)
```

For example, this captures the opened title-bar menu:

```bash
./build/markdower --sample fa --direction rtl --eval "openBrandMenu()" --screenshot menu.png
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
| Cycle text direction | `Ctrl+Shift+X` |
| Toggle theme | `Ctrl+Shift+D` |
| Larger / smaller / reset text | `Ctrl+=` / `Ctrl+-` / `Ctrl+0` |
| Undo / Redo (in the editor) | `Ctrl+Z` / `Ctrl+Y` |

## Written in Markdown

````markdown
# عنوان

متن **پررنگ**، *کج*، `کد درون‌خطی` و [پیوند](https://example.com).

> نقل‌قول
>
> - مورد اول
> - مورد دوم

- [x] کار انجام‌شده
- [ ] کار باقی‌مانده

```python
# Code blocks are always rendered left-to-right.
def greet(name: str) -> str:
    return f"سلام، {name}!"
```

| ویژگی | وضعیت |
| :--- | :---: |
| راست‌به‌چپ | ✅ |
````

## Project layout

```text
CMakeLists.txt
src/
  main.cpp                 App bootstrap, font loading, CLI, QML engine
  appcontroller.*          Persisted preferences, clipboard, URL opening
  documentcontroller.*     Document state, file I/O, recents, stats, auto-RTL
  markdownparser.*         Markdown block/inline parser + code syntax highlighter
  markdownhighlighter.*    Editor QSyntaxHighlighter
  editorbridge.*           Attaches the highlighter and direction to the QML TextArea
qml/
  Main.qml                 Frameless window, header, toolbar, workspace, dialogs
  Theme.qml                Light/dark palettes and shared tokens
  EditorPane.qml           Source editor and formatting commands
  PreviewPane.qml          Live preview host
  BlockView.qml            Renders parsed blocks (recursive block quotes)
  CodeBlock.qml            Always-LTR code block with copy button
  TableBlock.qml           GFM table renderer
  Icon.qml, IconButton.qml, WindowButton.qml, AppButton.qml,
  AppScrollBar.qml, Segmented.qml, MenuRow.qml
tests/
  tst_markdown.cpp         Qt Test suite
resources/
  fonts/                   Vazirmatn + JetBrains Mono (with OFL licenses)
  icons/                   Lucide icons (ISC)
  samples/                 Bundled Persian and English sample documents
```

## Design notes

- **Parsing**: The C++ parser produces a list of block objects. Inline Markdown is converted to a small, safe subset of rich-text HTML with colors supplied by the active theme. The QML preview renders blocks with native items, which allows real rounded code cards, tables, task checkboxes, and mirrored list markers that a single rich-text document could not provide.
- **RTL in preview**: The preview pane enables `LayoutMirroring` in RTL. Anchored elements (list markers, checkboxes, quote bars, table columns) mirror, while prose uses explicit `horizontalAlignment` and code blocks explicitly opt out of mirroring.
- **Code blocks**: Code HTML gets a left-to-right mark (`U+200E`) at the start of every line, uses non-breaking spaces to preserve indentation, and disables layout mirroring on the code text and its flickable, so no RTL document can flip or right-align it.
- **Editor highlighting**: `EditorBridge` receives the QML `TextArea`'s `QTextDocument` and installs a `QSyntaxHighlighter`. Formatting commands operate on plain text ranges and keep the Markdown source portable.
- **Frameless window**: The title bar uses `startSystemMove`, edges/corners use `startSystemResize`, and caption buttons are custom styled. Caption buttons stay on the physical top-right in RTL, matching desktop conventions.

## Fonts and icon licenses

- **Vazirmatn** by Saber Rastikerdar — SIL Open Font License 1.1. See `resources/fonts/Vazirmatn-OFL.txt`.
- **JetBrains Mono** by JetBrains — SIL Open Font License 1.1. See `resources/fonts/JetBrainsMono-OFL.txt`.
- **Lucide icons** — ISC License. See `resources/icons/LICENSE`.

The fonts and icons are bundled as resources so the application does not require network access or system-installed fonts.
