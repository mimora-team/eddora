# Changelog

All notable changes to Eddora are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and Eddora uses [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [1.7.2] - 2026-12-21

### Changed

- Added a reusable `Tests` workflow that runs the Qt Test suite on Linux,
  Windows and macOS for pushes to `dev`, pull requests and release packaging;
  packaging and publishing wait for every platform test to pass.

### Fixed

- Added `EDDORA_FORCE_BUILTIN_SPELL=1` to skip native OS spell services and
  use the bundled English and Arabic dictionaries. The macOS CI test job sets
  it so `NSSpellServer` timeouts cannot cause false spell-check results on
  headless runners.

## [1.7.1] - 2026-12-21

### Fixed

- Updated the spell-check integration test to use an unambiguous misspelling
  (`recieve`) instead of `tset`, which some native dictionaries accept as a
  valid word. The release test suite now passes on macOS and packaging can
  complete; application behavior is unchanged from 1.7.0.

## [1.7.0] - 2026-12-21

### Added

- Spell checking in the Write pane through native OS spell services (Windows
  Spell Checking API, macOS `NSSpellChecker`, Linux Enchant when installed)
  with bundled English and Arabic word lists as an offline fallback. Language is
  auto-detected from script plus dictionary-hit scoring, with a persisted
  language picker for manual override; probable typos are underlined, the
  status bar reports the typo count, and the formatting bar has a persisted
  spell-check toggle. Code blocks, inline code, URLs and Markdown syntax are
  excluded.
- Clicking or right-clicking an underlined typo opens a suggestion popup with
  replace, Ignore once and Add to dictionary actions; personal dictionary words
  persist in QSettings.
- Git-like local edit history per tab (`Ctrl+Shift+G`): snapshots are captured
  automatically after typing pauses and on save, manual snapshots can be added,
  revisions show `+added / −removed` line stats, and earlier versions can be
  previewed and restored non-destructively from the history dialog. File-backed
  history persists in the app data folder.
- A **Recent** submenu in the title-bar menu listing recent documents with
  per-file removal and a clear-all action.
- Collapsible headings in the preview: headings with content show a chevron
  that hides or reveals their section, including nested subsections, while
  keeping collapse state during live edits.
- Advanced find and replace in the Write pane (`Ctrl+F` / `Ctrl+H`) with match
  case, whole word and regular-expression options, live match counts,
  wrap-around previous/next navigation, replace current and replace all,
  regex capture replacements, a title-bar menu entry and keyboard shortcuts.

### Changed

- Simplified the title-bar menu into Document, Export and Help groups: removed
  Close tab, Find and replace, the theme switch and the Community section, and
  moved community links to the bottom of the About dialog.
- Kept the Write pane formatting bar fixed left-to-right in RTL documents; its
  controls, order and horizontal scroll direction no longer mirror.
- Moved the editor formatting and history controls from the separate window
  toolbar row into a compact formatting bar at the top of the Write pane, giving
  the document more vertical room; file actions remain in the title-bar menu
  and their keyboard shortcuts.
- Relicensed Eddora application code under the GNU General Public License,
  version 3 or later (`GPL-3.0-or-later`), with a separate brand and trademark
  policy in `TRADEMARK.md` covering the Eddora name, logo and visual identity.
  Updated the README, About dialog notice, website, installer and AppStream
  metadata, release workflow text and Product Hunt launch package for the
  open-source positioning.

### Fixed

- The Write pane scroll area now includes its text padding in the content
  height, so the last wrapped lines at the bottom of long documents can be
  scrolled fully into view.
- Menus and dialogs no longer leak mouse-wheel scrolling to the editor or
  preview pane behind them.
- PDF and HTML exports now fetch external `http`/`https` images and embed them
  in the exported file instead of dropping them, with redirect, timeout and
  response-size limits.

## [1.6.0] - 2026-12-20

### Added

- Community links in the title-bar menu and About dialog for GitHub
  Discussions, bug reports and feature requests, plus a **Copy diagnostics**
  action that copies version, OS, architecture, Qt, theme, view mode and editor
  direction without document content or file paths.
- Community links in the landing-page footer, GitHub issue forms for bug reports
  and feature requests, Discussions contact links, `SUPPORT.md`, `SECURITY.md`
  and a pinned community welcome post.

### Changed

- Replaced the Eddora app icon with a board-faithful serif E and quill matching
  `docs/Eddora Nordic App Branding Board.png`. Updated the vector sources in
  `resources/icons/` and `site/assets/icons/`, regenerated all PNG/ICO/ICNS
  rasters, favicons, the Linux launcher icon, WebP site screenshots, landing
  previews, the social preview image and curated screenshots, and refreshed the
  Product Hunt launch visuals to use the same mark.

## [1.5.0] - 2026-12-20

### Added

- Markdown list continuation in the editor: Enter continues bullet, numbered
  and task items at the same indentation and level (numbered items increment,
  tasks start unchecked), while Enter on an empty list item removes the marker
  into a normal line.
- Clickable task checkboxes in the preview that toggle the matching `- [ ]` /
  `- [x]` marker in the Markdown source.
- Last-session tab restore on startup, including unsaved drafts and the active
  tab; clean file tabs reload their latest content from disk.
- Mermaid diagrams: fenced ```` ```mermaid ```` blocks render offline to inline
  SVG with bundled beautiful-mermaid/ELK on QJSEngine, supporting flowcharts,
  sequence, state, class, ER and XY charts without a browser, WebView or
  network access.
- Mermaid diagram cards with Copy-source action and a clear error/source
  fallback for invalid or unsupported diagrams, plus inline SVG in self-contained
  HTML exports and rendered diagram images in PDF exports.
- Multi-tab editing: each tab keeps its own document text, file path, dirty
  state and detected direction, with a Nordic tab strip for switching,
  closing, dirty markers and opening new tabs.
- `Ctrl+W` closes the active tab, `Ctrl+Tab` / `Ctrl+Shift+Tab` cycle tabs,
  opening an already-open file focuses its existing tab, and the
  unsaved-changes guard walks through every dirty tab before closing the
  window.

### Changed

- The Arabic and English example documents now include a Mermaid diagram
  section; packaging installs them in an `examples` folder beside the
  executable and `--sample ar|en` loads them from there.
- UI chrome, empty states, formatting placeholders and editor snippets are
  English-only regardless of document direction.
- `Ctrl+N` opens a new tab; opening files, recents and dropped files reuse a
  pristine tab or open a new tab instead of replacing the active document.

### Removed

- Welcome example documents are no longer compiled into `resources.qrc` or
  loaded automatically on launch; fresh launches open a blank tab.

### Fixed

- Mermaid arrowheads now expand into explicit oriented SVG shapes instead of
  `<marker>` references that Qt's SVG engine drew sideways, so flowchart
  arrows point along their edges in the preview and exports.

## [1.4.0] - 2026-12-19

### Added

- Export as self-contained HTML with inline styling and local images embedded as
  base64 data URIs, plus A4 PDF export with RTL/LTR blocks, syntax-highlighted
  code, tables and images.
- `Ctrl+Shift+H` and `Ctrl+Shift+P` shortcuts and title-bar menu entries for
  HTML and PDF export.
- Keyboard shortcuts reference in the title-bar menu, also opened with `F1`
  or `Ctrl+/`, grouping document, view, heading and formatting shortcuts.
- `Ctrl+1`, `Ctrl+2`, `Ctrl+3` and `Ctrl+4` shortcuts for Heading 1–4.

### Changed

- Write, Split and Read view shortcuts moved to `Ctrl+Shift+1`,
  `Ctrl+Shift+2` and `Ctrl+Shift+3` so `Ctrl+1…4` can select headings.

### Fixed

- PDF images are scaled and centred to fit the actual page content width
  instead of relying on a fixed maximum width.
- Exported HTML and PDF files now resolve extensionless local image references
  by probing common image suffixes, embedding them as base64 in HTML and as
  PDF image resources.
- Preview links now show a pointing-hand cursor on hover.
- PDF code blocks now split between pages inside the content area instead of
  extending their dark background through the page header and footer margins.
- Dark-theme icon contrast for the title-bar menu, theme toggle and window
  caption buttons by tinting SVG icons directly from the active theme color.
- Darker preview link color for readable URLs on the ivory paper.
- Dark-theme active styling for the scroll-sync and word-wrap toggles.

## [1.3.0] - 2026-12-18

### Added

- Scroll-synced editor and preview panes with a persisted toggle in both pane headers.
- Paragraph-based preview direction detection: headings, paragraphs, list items,
  block quotes, and tables choose RTL or LTR independently within the same document.
- Visual Markdown styling in the editor pane for headings, bold/italic/
  strikethrough text, inline code, links, and dark Nordic code blocks.
- Independent editor-pane RTL/LTR control; the preview direction is automatic
  and the window chrome, menus, and dialogs stay fixed LTR.
- Heading 3 and Heading 4 formatting buttons, plus a table-layout insertion button
  with direction-aware placeholder headings.
- Persisted window size and maximized state between sessions.
- Read mode is read-only: the editor pane is unfocused and cannot be edited while reading.
- Page Up and Page Down scrolling in the editor pane, keeping the caret and
  line/column status in sync.
- Shared centered tooltips that flip above controls near the bottom edge.
- Editorial landing-page redesign with responsive mobile navigation, theme-color
  sync, refreshed preview captures, and a new social preview image.
- Shared Mimora contributor guide (`docs/mimora-agents-template.md`) linked from
  the Eddora contributor guide.

### Changed

- Replaced the title-bar direction selector with an editor-header direction
  control; direction now applies only to document panes.
- Removed the Samples section from the Eddora menu. Bundled samples remain
  available with `--sample ar|en`.
- Updated README, contributor guide, bundled English sample, screenshots, and
  site copy for the new direction, reading, and editor behavior.

### Fixed

- Editor direction changes now update paragraph base direction, sentence flow,
  punctuation placement, and alignment immediately in both RTL and LTR modes.
- Fenced code blocks in the editor pane always render left-to-right and
  left-aligned, even inside RTL paragraphs.
- RTL editor paragraphs stay right-aligned while LTR paragraphs stay left-aligned.
- Prevented hidden editor text from being edited while in Reading mode.
- Tooltips now align to the center of their controls instead of drifting or
  overlapping neighboring controls.
- Preview direction is no longer manually changeable and always follows
  automatic per-paragraph detection.

## [1.2.4] - 2026-12-17

### Fixed

- Automatically retry failed GitHub Pages deployments for transient Pages
  artifact API errors.

## [1.2.3] - 2026-12-17

### Changed

- Build both Intel and Apple-silicon macOS DMGs on Intel runners from Qt's
  universal package, avoiding GitHub-hosted arm64 runner capacity delays.

## [1.2.2] - 2026-12-17

### Fixed

- Automatically retry release packaging jobs when hosted macOS arm64 runners
  are temporarily unavailable.

## [1.2.1] - 2026-12-17

### Fixed

- Fixed platform-independent tests and Linux/Flatpak release packaging so all
  release assets publish together.

## [1.2.0] - 2026-12-17

### Added

- Reliable preview and editor scrollbars.
- Manual RTL/LTR page-direction control.
- Embedded Windows and macOS application icons.
- Mimora Team copyright attribution.
- Official release packaging for Windows, macOS, and Linux, plus the GitHub
  Pages landing page.

## [1.1.0] - 2026-12-17

### Changed

- Nordic Eddora rebrand with monogram icons, Nordic blue/ivory/rune-gold themes,
  Arabic RTL sample, Cormorant Garamond display typography, and refreshed
  screenshots.

## [1.0.0] - 2026-12-17

### Added

- First stable Markdown editor release with RTL support, Vazirmatn, LTR code
  blocks, and dark and light themes.
