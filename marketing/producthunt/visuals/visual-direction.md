# Visual direction — Eddora on Product Hunt

**Prepared:** 2026-12-20 · **Launch baseline:** v1.7.0
**Related:** [`gallery-storyboard.md`](gallery-storyboard.md) · [`assets/README.md`](assets/README.md) · [`../video/storyboard.md`](../video/storyboard.md) · [`../research/product-audit.md`](../research/product-audit.md)

---

## 1. Creative direction

**One sentence:** *A quiet Nordic writing room, shown through the real application.*

Eddora’s launch should feel like opening a well-made object, not watching an ad. The visual system already exists on the website and branding board; the Product Hunt assets extend it instead of inventing a new look.

### Principles

1. **Real app screenshots are the hero.** Every gallery card is built around a genuine Eddora capture. No fake UI, no illustrated “laptop mockup”, no invented feature panels.
2. **Warm paper against deep blue.** Nordic night (`#071B2D`-family backgrounds) makes the ivory preview sheet glow. Ivory text on deep blue; gold used only for small accents, never floods.
3. **Editorial layout, not dashboard clutter.** A narrow Cormorant Garamond headline column on the left, a large screenshot window on the right, a restrained header/footer. One idea per card.
4. **Typography does the branding.** Cormorant Garamond for headlines and “Eddora”; Vazirmatn for supporting copy and Arabic; JetBrains Mono for small numbered labels and URLs. This is the same trio the app bundles, so the campaign feels native to the product.
5. **Mimora is a signature, not a headline.** A small “A PRODUCT OF MIMORA TEAM” line and the official wordmark on the final card; never larger than Eddora’s identity.
6. **Calm, not sterile.** Generous margins, soft shadows, thin ivory hairlines, one small gold diamond. No neon gradients, no glassmorphism, no fake urgency badges, no stock photography.
7. **RTL is shown, not explained only in words.** Arabic appears in real screenshots with right-aligned headings, lists, tables and an LTR code block — always with English UI chrome and a clear caption, so it reads as a feature for a broad audience, not a language-specific product.

### Brand tokens used

| Token | Hex | Use in launch visuals |
| :--- | :--- | :--- |
| Nordic Blue / night base | `#0B2D4B`, deep gradient to `#071B2D` / `#04101C` | Gallery canvas, headline text on ivory |
| Fjord Blue | `#4A7CA6` | Quiet background glow behind screenshots |
| Ivory Cream | `#F7F6F1` / `#FAF7EE` | Headlines, paper reference, screenshot chrome |
| Stone / muted blue-greys | `#6B7280`, `#B8C7D6`, `#8CA2B5` | Supporting text and micro-labels |
| Rune Gold | `#D4AF37`, text `#DCC05E` | Kicker diamond, tiny rule, small emphasis |
| Code navy (in app) | `#071C2F` / `#051625` | Comes from real app screenshots |

Typography files used: `resources/fonts/CormorantGaramond-Bold.ttf`, `Vazirmatn-Regular.ttf`, `JetBrainsMono-Medium.ttf` (SIL OFL). Logo: the board-faithful app icon `resources/icons/eddora-512.png` (copied by `build_gallery.py` into `assets/source/eddora-icon-512.png`); the bundled `resources/icons/eddora-icon-*.svg` masters and site icons carry the same design. Parent mark: official `site/assets/mimora/wordmark-dark.webp` (from mimora-team/website; never redraw).

---

## 2. Product thumbnail / logo

**Product Hunt guidance:** logo required; recommended 240×240 px; JPG, PNG or GIF up to 2 MB. It appears in the leaderboard next to the product name and can appear on light or dark surfaces.

### Concept: “The mark, as on the board”

- Use the **branding-board app icon** (`docs/Eddora Nordic App Branding Board.png`, top-right **APP ICON (DARK)**): the classic serif **E** crossed by a tucked white quill inside a deep Nordic-blue rounded square. The earlier icon, which used a Cormorant-style E and a gold-lined quill, has been replaced across the repository (app resources, site assets, screenshots and launch visuals).
- **Do not add text, badges, borders, ribbons or a background plate.** The rounded square already has transparent corners; it sits cleanly on Product Hunt’s light or dark leaderboard.
- **Do not redraw or recolor** the mark or replace it with a different letterform. The master is the repository's board-faithful vector-derived icon (`resources/icons/eddora-512.png`), copied by `build_gallery.py`.
- The thumbnail is the only place where the icon appears alone; gallery cards pair the same board-faithful icon with the “Eddora” wordmark.

### Delivered files

| File | Size | Format | Status |
| :--- | :--- | :--- | :--- |
| [`assets/thumbnail-240.png`](assets/thumbnail-240.png) | 240×240 px, 29 KB | PNG, RGBA | **Ready to upload** — downscaled from the repository icon master |
| [`assets/thumbnail-512.png`](assets/thumbnail-512.png) | 512×512 px, 64 KB | PNG, RGBA | Ready for other listings/press |
| [`assets/source/eddora-icon-512.png`](assets/source/eddora-icon-512.png) | 512×512 px, 64 KB | PNG, RGBA | Source icon master copied from `resources/icons/eddora-512.png` |

**Production instructions (if the branding board changes):** update the board file and the `resources/icons/eddora-icon-*.svg` masters (then regenerate the repository PNG/ICO/ICNS assets from the SVG), then rerun `python marketing/producthunt/visuals/build_gallery.py` so the thumbnail, gallery headers and cards pick up the new icon. Do not substitute a different icon drawing; do not hand-upscale or redraw the mark.

**Alt text:** “Eddora app icon — a serif E crossed by a quill in a deep Nordic-blue rounded square.”

---

## 3. Gallery images — overview

**Product Hunt guidance (verified 2026-12-20):** at least 1 image required; 3+ recommended; recommended size **1270×760 px**. Add videos/demos separately. Seven cards tell the whole story in roughly 30 seconds of scrolling.

### Format and technical specs

| Spec | Value |
| :--- | :--- |
| Dimensions | **1270 × 760 px** (exact) |
| Colour | sRGB, 8-bit RGB PNG |
| File size | 160–290 KB each (well below the 2 MB logo limit; check the live form for any gallery limit) |
| Naming | `01-hero-workspace.png` … `07-offline-mimora.png` |
| Order | Upload in numeric order |
| Safe margins | 64 px left/right, text column 360 px; screenshots end at x ≈ 1206 |
| Text in asset | Cormorant Garamond Bold headlines, Vazirmatn body, JetBrains Mono labels; never smaller than 10.5 px for micro-labels |
| Status | **All 7 delivered** in [`assets/gallery/`](assets/gallery/), built from real captures and the board-faithful app icon via [`build_gallery.py`](build_gallery.py) |

### Story arc (details, alt text and layout in [`gallery-storyboard.md`](gallery-storyboard.md))

| # | File | One idea | Headline |
| :---: | :--- | :--- | :--- |
| 01 | [`01-hero-workspace.png`](assets/gallery/01-hero-workspace.png) | What it is + the RTL/LTR difference in one look | A calm Markdown editor for every direction. |
| 02 | [`02-split-workspace.png`](assets/gallery/02-split-workspace.png) | The core editing experience in daylight | Source on one side. Rendered page on the other. |
| 03 | [`03-bidirectional.png`](assets/gallery/03-bidirectional.png) | Proof: RTL prose with LTR code, tasks, tables, diagram | Right-to-left prose. Left-to-right code. |
| 04 | [`04-direction-control.png`](assets/gallery/04-direction-control.png) | The manual editor control / automatic preview | You set the editor. The preview follows the text. |
| 05 | [`05-mermaid-offline.png`](assets/gallery/05-mermaid-offline.png) | Diagrams without a browser or network | Mermaid diagrams without leaving Eddora. |
| 06 | [`06-themes-typography.png`](assets/gallery/06-themes-typography.png) | Light/dark themes + bundled type | Nordic night. Nordic daylight. |
| 07 | [`07-offline-mimora.png`](assets/gallery/07-offline-mimora.png) | Privacy/offline + Mimora signature + CTA | Your writing stays with you. |

**If Product Hunt’s live form limits the gallery to fewer than seven images:** keep **01, 03, 05, 07** first (hero, proof, diagram, close), then add **02, 04, 06** as space allows. The same seven images work on X, the website’s press section and Reddit as individual attachments.

### Why these screenshots

- Only v1.7.0-released UI is shown. `docs/screenshots/dark-menu-rtl.png` and `light-about.png` were refreshed from v1.7.0 and now show the released community links and Copy diagnostics UI, but the gallery cards do not embed them; the seven-card story focuses on the writing workspace.
- Arabic is the RTL reference, matching brand rules; interface chrome stays English. Never create an all-Arabic UI mockup.
- Real app screenshots are preferred over illustrated mockups. The only new capture is `assets/source/write-mode-light.png`, taken from the built app via the official `--screenshot` flag with a clean demo document; see [`assets/README.md`](assets/README.md).

---

## 4. Demo video (concept)

Product Hunt recommends adding a short demo video; it can be a simple screen recording with or without voice. A 45–50 second, 1920×1080 / 30 fps film is specified in [`../video/storyboard.md`](../video/storyboard.md). **Status: not yet recorded — manual task.** It uses only real app interactions and ends with a small Mimora signature.

---

## 5. Production status and remaining visual tasks

| Deliverable | Status | Notes |
| :--- | :--- | :--- |
| Product thumbnail 240×240 | **Done** | `assets/thumbnail-240.png`; board-faithful icon, upload as-is |
| Gallery images (7 × 1270×760) | **Done** | `assets/gallery/01…07`; regenerate with script if app screenshots change |
| Alt text and captions | **Done** | In [`gallery-storyboard.md`](gallery-storyboard.md) |
| Mimora wordmark integration | **Done** on gallery card 07 + top micro-line | Uses official site asset, not redrawn |
| Demo video | **Manual** | Record, edit and upload per [`../video/storyboard.md`](../video/storyboard.md); allow ~12 hours for YouTube processing |
| Product Hunt upload | **Manual** | Upload logo + 7 gallery images + optional video; verify cropped previews in PH |
| Optional 15–20 s vertical cutdown | Optional | Re-cut scenes 2–3 from the same capture for X/Reels; not required for launch |
| Re-capture after any post-launch UI change | Manual | Do not use assets from a different release without re-running QA |

**Regeneration command (from repository root):**

```powershell
python marketing/producthunt/visuals/build_gallery.py
```

Requires Python 3 + Pillow; reads only existing repository assets and writes derivative images into `marketing/producthunt/visuals/assets/`. It does not touch app code, screenshots or the site.

---

## 6. Visual do / don’t

| Do | Don’t |
| :--- | :--- |
| Show real screenshots with English chrome and readable type. | Build fake UI, fictional menus or a non-existent feature panel. |
| Keep one gold accent per card; let ivory paper carry the contrast. | Flood the canvas with gold, neon gradients or heavy glows. |
| Use Cormorant Garamond / Vazirmatn / JetBrains Mono from the repo. | Use stock fonts or stretch text; never italicize Arabic or letterspace it. |
| Preserve official logo/wordmark aspect ratios and clear space. | Recolor, redraw or merge Eddora and Mimora marks. |
| Put Mimora small and in the footer/end card. | Make Mimora the headline or add it to the Product Hunt product name/thumbnail. |
| Use the approved screenshots for a released version. | Use unreleased branch screenshots, personal file paths or notifications. |
| Keep copy short and legible on mobile Product Hunt cards. | Add paragraphs of feature copy into an image. |
