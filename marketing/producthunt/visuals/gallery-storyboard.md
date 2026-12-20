# Gallery storyboard and image specifications

**Format:** 7 images · **Documented:** 2026-12-20 · **Status:** all seven delivered as real-screenshot composites in [`assets/gallery/`](assets/gallery/)
**Canvas:** 1270 × 760 px, sRGB PNG, ~160–290 KB each
**Upload order:** 01 → 07

Every card uses the same rail: the board-faithful dark app icon (`assets/source/eddora-icon-512.png`, copied from `resources/icons/eddora-512.png`) + “Eddora” wordmark top-left, “A PRODUCT OF MIMORA TEAM” micro-label top-right, a Cormorant Garamond headline and short Vazirmatn body on the left (x = 64 px, max width 360 px), and a real application screenshot on the right. The footer carries the gold rule, `WRITE · ORGANIZE · EXPLORE` and `EDDORA.MIMORA.DEV` — except card 07, which replaces it with the official Mimora wordmark block.

**Screenshot note:** all screenshots depict released Eddora v1.7.0 features. The gallery uses the core writing views; `docs/screenshots/dark-menu-rtl.png` and `light-about.png` were refreshed from v1.7.0 with the released community links and Copy diagnostics UI but are not part of the seven-card gallery. Existing source files come from `docs/screenshots/`; `write-mode-light.png` was captured from the v1.7.0 app with the official `--screenshot` flag using a clean demo document.

---

## Card 01 — Hero / The workspace

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/01-hero-workspace.png`](assets/gallery/01-hero-workspace.png) |
| **Purpose** | Stop the scroll, establish category (“Markdown editor”) and the distinctive difference (RTL/LTR) with Eddora’s signature Nordic night look. |
| **Headline** | A calm Markdown editor for every direction. |
| **Supporting text** | Write in Markdown with a live preview that handles RTL and LTR in the same document. |
| **Kicker** | 01 / 07 · THE WORKSPACE |
| **Screenshot / source** | `docs/screenshots/dark-rtl.png` — dark theme, Arabic RTL example (`welcome-ar.md`), split editor + preview. Real app capture. |
| **Layout** | Left copy column; screenshot at x = 452, y = 128, width 754 px, rounded corners, hairline border, soft shadow. |
| **Dimensions** | 1270 × 760 px (206 KB) |
| **Production instructions** | Delivered. If rebuilding, use `dark-rtl.png` (not the menu/About shots) and re-run `build_gallery.py`. Do not replace Arabic with an invented mockup. Keep the headline to three lines and ensure a clean gap before the screenshot. |
| **Alt text** | “Eddora in dark Nordic theme showing Markdown source in an RTL editor beside an ivory-paper preview of the Arabic example document.” |

---

## Card 02 — Focused split workspace

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/02-split-workspace.png`](assets/gallery/02-split-workspace.png) |
| **Purpose** | Show the core daily experience in the light theme: source and rendered page side by side, tabs, toolbar, checklist, status bar. |
| **Headline** | Source on one side. Rendered page on the other. |
| **Supporting text** | Smart list continuation, clickable checklists and tabs that reopen where you left off. |
| **Kicker** | 02 / 07 · FOCUSED EDITING |
| **Screenshot / source** | `docs/screenshots/light-ltr.png` — light theme, English example, split view. Real app capture. |
| **Layout** | Same landscape template; screenshot fills the right side. |
| **Dimensions** | 1270 × 760 px (277 KB) |
| **Production instructions** | Delivered. Keep the light-theme contrast; do not tint the ivory paper. If the sample document changes, recapture from the release build and update this file. |
| **Alt text** | “Eddora light theme with Markdown source and rendered preview side by side, showing a wrapped document, formatting toolbar and task checklist.” |

---

## Card 03 — Bidirectional by design (proof)

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/03-bidirectional.png`](assets/gallery/03-bidirectional.png) |
| **Purpose** | Deliver proof of the headline promise: RTL prose with LTR code, a task list, a comparison table, a Mermaid diagram and proper alignment — all in one real preview. |
| **Headline** | Right-to-left prose. Left-to-right code. |
| **Supporting text** | The preview detects direction per block. Headings, lists, quotes and tables follow the text; code stays LTR. |
| **Kicker** | 03 / 07 · BIDIRECTIONAL BY DESIGN |
| **Screenshot / source** | `docs/screenshots/light-features-rtl.png` — 1600×1475 portrait capture of the Arabic RTL feature sample (`eddora-features-ar.md`) in Read mode. Real app capture. |
| **Layout** | Tall portrait card: copy column on the left; screenshot scaled to 690 px high (≈749 px wide), placed at x = 506, y = 34. |
| **Dimensions** | 1270 × 760 px (166 KB) |
| **Production instructions** | Delivered. This card intentionally uses a portrait capture; keep the screenshot tall so the code card, task state, table and diagram are legible. Do not crop out the LTR code block — it is the proof point. |
| **Alt text** | “Eddora preview of an Arabic RTL document with an LTR Python code block, checked and unchecked tasks, a right-to-left comparison table and a small Mermaid diagram.” |

---

## Card 04 — Direction control

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/04-direction-control.png`](assets/gallery/04-direction-control.png) |
| **Purpose** | Clarify the manual/automatic model: the writer controls the editor pane, while the preview tracks each block’s own text. A unique, easily misunderstood feature. |
| **Headline** | You set the editor. The preview follows the text. |
| **Supporting text** | Switch the editor pane between RTL and LTR whenever you like. The preview follows each block automatically. |
| **Kicker** | 04 / 07 · YOUR WRITING DIRECTION |
| **Screenshot / source** | `docs/screenshots/forced-rtl-english.png` — dark theme, English document with the editor pane forced to RTL while the preview automatically renders LTR blocks. Real app capture. |
| **Layout** | Landscape template; screenshot at the same right-side position. The visible editor header pill (RTL) and LTR preview make the contrast obvious. |
| **Dimensions** | 1270 × 760 px (288 KB) |
| **Production instructions** | Delivered. Do not add arrows or callout stickers over the screenshot; the state is already legible. If a future capture is used, ensure the editor header pill and preview are both visible. |
| **Alt text** | “Eddora dark theme showing an English document with its editor pane switched to RTL, while the preview shows the same document left-aligned in LTR.” |

---

## Card 05 — Offline Mermaid diagrams

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/05-mermaid-offline.png`](assets/gallery/05-mermaid-offline.png) |
| **Purpose** | Show a feature that is both practical and distinctive: Mermaid flowcharts and sequence diagrams rendered in-app without a browser or network. |
| **Headline** | Mermaid diagrams without leaving Eddora. |
| **Supporting text** | Flowcharts and sequence diagrams render to crisp SVG offline, then embed in HTML and PDF exports. |
| **Kicker** | 05 / 07 · DIAGRAMS, OFFLINE |
| **Screenshot / source** | `docs/screenshots/light-mermaid.png` — light theme, Mermaid source and two rendered diagram cards (flowchart and sequence) with Copy actions. Real app capture. |
| **Layout** | Landscape template. The screenshot shows the source on the left and the two rendered diagrams on the right. |
| **Dimensions** | 1270 × 760 px (182 KB) |
| **Production instructions** | Delivered. Keep the diagram cards unaltered; do not overlay a “no internet” badge over the app UI — the supporting copy already makes the offline point. |
| **Alt text** | “Eddora light theme showing Mermaid source for a flowchart and a sequence diagram beside their rendered diagram cards.” |

---

## Card 06 — Themes and typography

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/06-themes-typography.png`](assets/gallery/06-themes-typography.png) |
| **Purpose** | Let the visual identity do some of the selling: Nordic night vs Nordic daylight, warm paper, serif display type, bundled fonts for Latin and Arabic script. |
| **Headline** | Nordic night. Nordic daylight. |
| **Supporting text** | Deep blue and ivory, or warm paper and Nordic ink — with bundled fonts for Latin and Arabic script. |
| **Kicker** | 06 / 07 · THEMES & TYPOGRAPHY |
| **Screenshot / source** | Two real captures: `docs/screenshots/dark-rtl.png` (top) and `docs/screenshots/light-ltr.png` (bottom). |
| **Layout** | Two staggered screenshot cards on the right: top at x = 442, y = 38, width 546 px; bottom at x = 648, y = 378, width 546 px. Same shadow/border treatment. |
| **Dimensions** | 1270 × 760 px (280 KB) |
| **Production instructions** | Delivered. Keep both screenshots scaled proportionally; do not place them over the copy column. This card does not claim a font picker or custom themes; “bundled fonts” is the accurate phrase. |
| **Alt text** | “Two Eddora screenshots stacked on a deep-blue background: the dark Nordic night theme with an RTL document above, and the light Nordic daylight theme with an English document below.” |

---

## Card 07 — Offline, private, and made by Mimora

| Field | Specification |
| :--- | :--- |
| **File** | [`assets/gallery/07-offline-mimora.png`](assets/gallery/07-offline-mimora.png) |
| **Purpose** | Close on the trust promise (offline, no account, no telemetry), show the clean Write mode, and introduce Mimora naturally as the maker. |
| **Headline** | Your writing stays with you. |
| **Supporting text** | No account. No telemetry. No connection needed to write. Eddora is made by Mimora Team, an independent software studio. |
| **Kicker** | 07 / 07 · OFFLINE & PRIVATE |
| **Screenshot / source** | `assets/source/write-mode-light.png` (1750×1125) — real Eddora capture in Write mode, light theme, using `assets/source/write-mode-demo.md`. See [`assets/README.md`](assets/README.md) for capture command. |
| **Layout** | Landscape template on the right. At bottom-left, replacing the usual footer: “A PRODUCT OF” + official Mimora wordmark (`site/assets/mimora/wordmark-dark.webp`, preserved aspect ratio, 25 px high) + `MIMORA.DEV · EDDORA.MIMORA.DEV`. |
| **Dimensions** | 1270 × 760 px (159 KB) |
| **Production instructions** | Delivered. Use only the official Mimora wordmark; do not redraw, crop or recolor. If Mimora updates its brand asset, copy the approved derivative from `mimora-team/website` and update `build_gallery.py`. |
| **Alt text** | “Eddora light theme in Write mode with a clean Markdown document, and a footer reading ‘A product of Mimora’ beside the Mimora wordmark.” |
| **Open-source variant** | Not produced. Once the GPL-licensed release is live, card 07 can be regenerated with a GitHub community line and “Open source, open to feedback”; current assets remain usable either way. |

---

## 1. Upload checklist

- [ ] Upload `assets/thumbnail-240.png` in the Logo box and inspect at leaderboard size.
- [ ] Upload gallery images 01 → 07 (PNG). Confirm order and that nothing is cropped in the Product Hunt preview.
- [ ] If the form has a lower image cap, keep 01, 03, 05, 07 and add 02, 04, 06 as space allows.
- [ ] Copy each alt/caption line above into Product Hunt’s image alt/caption fields if present.
- [ ] Keep source files (`assets/source/`, `build_gallery.py`) with the campaign, not in the Product Hunt gallery.
- [ ] Do not upload `dark-menu-rtl.png`, `light-about.png`, personal screenshots or images showing local file paths.
- [ ] Ensure media does not imply custom font controls, LaTeX, sync, mobile or other unverified features; keep open-source claims tied to the GPL-3.0-or-later release.

## 2. Rebuild instructions

From repository root:

```powershell
python marketing/producthunt/visuals/build_gallery.py
```

The script is deterministic and reads only repository assets. If a screenshot is updated, replace the source file in `docs/screenshots/` (for released UI only) or `assets/source/` and rerun; verify each output image visually before uploading. The script supersamples at 2× and downsamples with Lanczos for clean type.
