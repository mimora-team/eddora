# Changelog

All notable changes to Eddora are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and Eddora uses [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Android APK packaging for arm64-v8a (`packaging/android/` manifest,
  launcher mipmaps and FileProvider paths; `dev.mimora.eddora` application id;
  CMake Android target properties and version code derived from the project
  version).
- Android release job that builds `Eddora-<version>-android-arm64-v8a.apk`
  with Qt 6.9.3 for Android, JDK 17, Android SDK 35 and NDK 27.2.12479018,
  using optional `ANDROID_KEYSTORE_*` secrets for release signing and a
  debug-signed fallback otherwise.
- Compact touch layout for narrow Android windows: brand-only header,
  horizontally scrollable formatting toolbar, stacked Split view with a
  horizontal drag handle, safe-area insets and native platform window chrome.
- Android Storage Access Framework `content://` document reading, writing and
  save suggestions, plus preserved `content://` recent entries.
- Android download card and platform summary on the landing page, with README
  and contributor guide updates.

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
