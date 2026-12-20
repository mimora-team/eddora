# Visual assets — provenance and usage

All files in this folder were produced for the Eddora Product Hunt launch package on **2026-12-20** from repository assets. Nothing here changes the application, the landing page or existing screenshots.

## Contents

| Path | What it is | Dimensions | Size | Status |
| :--- | :--- | :--- | ---: | :--- |
| `thumbnail-240.png` | Product Hunt logo / thumbnail, downscaled from the repository icon master (`source/eddora-icon-512.png`) | 240 × 240 | 29 KB | Ready to upload |
| `thumbnail-512.png` | 512 px copy of the icon for press/directories | 512 × 512 | 64 KB | Ready |
| `source/eddora-icon-512.png` | Copy of `resources/icons/eddora-512.png`; drives the thumbnail and every gallery header | 512 × 512 | 64 KB | Source |
| `gallery/01-hero-workspace.png` | Gallery card 01 (real screenshot composite) | 1270 × 760 | 206 KB | Ready to upload |
| `gallery/02-split-workspace.png` | Gallery card 02 | 1270 × 760 | 277 KB | Ready to upload |
| `gallery/03-bidirectional.png` | Gallery card 03 | 1270 × 760 | 166 KB | Ready to upload |
| `gallery/04-direction-control.png` | Gallery card 04 | 1270 × 760 | 288 KB | Ready to upload |
| `gallery/05-mermaid-offline.png` | Gallery card 05 | 1270 × 760 | 182 KB | Ready to upload |
| `gallery/06-themes-typography.png` | Gallery card 06 | 1270 × 760 | 280 KB | Ready to upload |
| `gallery/07-offline-mimora.png` | Gallery card 07 | 1270 × 760 | 159 KB | Ready to upload |
| `source/write-mode-light.png` | New real app capture used in card 07 (not for direct upload) | 1750 × 1125 | 152 KB | Source |
| `source/write-mode-demo.md` | Clean demo document used for the Write-mode capture | — | <1 KB | Source |

Build script: [`../build_gallery.py`](../build_gallery.py) · Storyboard: [`../gallery-storyboard.md`](../gallery-storyboard.md) · Direction: [`../visual-direction.md`](../visual-direction.md)

## Source provenance

- **App screenshots in `gallery/`:** derived from existing captures in `docs/screenshots/` — `dark-rtl.png`, `light-ltr.png`, `light-features-rtl.png`, `forced-rtl-english.png`, `light-mermaid.png`. Those are real Eddora application captures of v1.5.0 features. Only released UI is visible; the unreleased `dark-menu-rtl.png` and `light-about.png` from `feature/community-links` are deliberately not used.
- **New Write-mode capture:** `source/write-mode-light.png` was captured directly from the built desktop app (which reports `Eddora 1.5.0`) using its supported CLI screenshot flag and a fresh temporary settings file (so no personal recents/session were involved). It shows released Write mode, light theme, LTR editor direction, with the clean document in `source/write-mode-demo.md`.

  ```powershell
  Copy-Item -Recurse resources\samples build\examples -Force   # only if examples are missing
  $env:EDDORA_TEST_SETTINGS = "$env:TEMP\eddora-gallery.ini"   # temporary settings; never real user settings
  .\build\eddora.exe "marketing\producthunt\visuals\assets\source\write-mode-demo.md" `
    --theme light --direction ltr --view edit --size 1400x900 `
    --screenshot "marketing\producthunt\visuals\assets\source\write-mode-light.png"
  Remove-Item Env:EDDORA_TEST_SETTINGS
  ```

  The 1750 × 1125 output reflects the app’s window scaling on the capture machine; the build script scales it proportionally into the 1270 × 760 card.

- **Eddora icon (board-faithful everywhere):** the source of truth is the board’s **APP ICON (DARK)** at the top-right of `docs/Eddora Nordic App Branding Board.png` and its large primary logo mark (which gives the feather and E clean, detailed edges). The vector masters `resources/icons/eddora-icon-dark.svg` and `eddora-icon-light.svg` (mirrored in `site/assets/icons/`) are board-faithful paths traced from the board’s large mark; all PNG/ICO/ICNS rasters, favicons, the Linux launcher icon, screenshots, WebP site copies, landing previews and the OG image were regenerated from them. `build_gallery.py` copies `resources/icons/eddora-512.png` to `source/eddora-icon-512.png`; `thumbnail-240.png`, `thumbnail-512.png` and the 36 px gallery header icon are downscaled from that copy, so the thumbnail and gallery headers now use the same crisp vector-derived icon as the app and website.
- **Mimora wordmark:** `site/assets/mimora/wordmark-dark.webp` — the approved derivative from https://github.com/mimora-team/website (see `site/assets/mimora/README.md`). Kept at aspect ratio; 25 px high in card 07; never stretched, recolored or redrawn.
- **Fonts in graphics:** `resources/fonts/CormorantGaramond-Bold.ttf`, `Vazirmatn-Regular.ttf`, `JetBrainsMono-Medium.ttf` — SIL Open Font License 1.1; license files live beside the fonts in `resources/fonts/`.
- **Background:** a simple deep-navy/fjord gradient drawn by `build_gallery.py` using Eddora palette tokens.

## Rebuild

From the repository root:

```powershell
python marketing/producthunt/visuals/build_gallery.py
```

Requires Python 3 and Pillow. The script copies `resources/icons/eddora-512.png` to `source/eddora-icon-512.png`, then overwrites `thumbnail-240.png`, `thumbnail-512.png` and `gallery/*.png` deterministically. Preview every image before uploading, especially if the branding board, any source screenshot or a brand token changes.

## Usage and copyright

These assets are launch materials for **Eddora**, a product of **Mimora Team** (© 2026 Mimora Team). They may be uploaded to Eddora’s Product Hunt page and Eddora/Mimora social accounts. Do not reuse the Eddora icon, screenshots or Mimora wordmark as a new product identity, recolor them, or separate the Mimora wordmark from its approved aspect ratio. Third-party font rights remain with their authors under the OFL.
