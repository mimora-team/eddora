# Demo video storyboard

**Working title:** “Every direction” · **Runtime target:** 48 seconds (within Product Hunt’s recommended short demo range)
**Format:** 1920 × 1080, 16:9, 30 fps, H.264 MP4 · WebM optional
**Status:** **Concept only — not recorded.** Screen recording, edit, music licensing (if any), human voiceover and upload are manual tasks.
**Related:** [`../visuals/visual-direction.md`](../visuals/visual-direction.md) · [`../submission/product-hunt.md`](../submission/product-hunt.md)

---

## 1. Creative brief

Show the **real application doing real work**. No fake interface, no promo-only animation, no stock laptop footage. The film should feel like sitting beside the maker for 45 seconds while they show the few things Eddora does that matter: writing in both directions, code that stays LTR, offline diagrams, and a calm workspace that remembers where you were.

- **Audience:** Product Hunt makers and early adopters, many of whom skim with sound off. On-screen text must carry the story; voiceover and music are support.
- **Tone:** quiet confidence, clear English, no hype, no hard-sell. The UI is the star.
- **Product facts only:** every action in the storyboard exists in Eddora. Do not show or mention custom font pickers, sync, mobile apps, LaTeX, AI or auto-update. You may mention “open source under GPL-3.0-or-later” once the GPL-licensed release is live (optional end-card line).
- **Mimora:** small signature on the end card only.
- **Captions:** burn in short on-screen text (or add a clean SRT) and keep it above the lower-third UI so it never covers the editor content. Do not auto-generate sloppy captions. Use American English spelling consistent with the website/PH page.

---

## 2. Scene-by-scene storyboard

| Time | Scene | Picture (real app action) | On-screen text | Voiceover (optional) | Transition |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **0:00–0:04** | **1. Cold open** | Real Eddora window in dark theme, split view, Arabic RTL sample already open (`welcome-ar.md`), cursor blinking in editor. No logo-only intro. The app fades in from a deep navy frame (or hard cut from navy). | Lower-left: **Eddora — A calm Markdown editor for RTL and LTR writing.** | “This is Eddora — a calm desktop Markdown editor that works in both directions.” | 120 ms dissolve from navy to app; hard cut out. |
| **0:04–0:13** | **2. Write and see it** | Light theme, split view, clean English demo document. Type a heading and a two-line paragraph; live preview updates beside it. Press Enter on a bullet item to show the next item continuing at the same indent; press Enter on an empty item to clear the marker. Click an unchecked task checkbox in the preview; the matching `- [ ]` becomes `- [x]` in the editor. Slow down or pause briefly so the change is readable. Use 100% zoom. | 0:05 **Live preview, side by side.** · 0:09 **Smart lists. Clickable tasks.** | “Write in Markdown with the rendered page beside it. Lists continue as you type, and tasks can be checked right in the preview.” | Hard cut to dark theme. |
| **0:13–0:24** | **3. Every direction** | Dark theme, split view, Arabic RTL example (`welcome-ar.md`) or the RTL feature document. Show right-aligned Arabic paragraphs, list, tasks and table. Click the **RTL / LTR** pill in the editor header (or press `Ctrl+Shift+X`) to switch the editor pane; show the preview direction staying automatic. Scroll to the code block: Arabic comments inside a left-to-right, left-aligned Python/QML block. Hold for 2 seconds so the contrast is clear. | 0:14 **RTL prose. LTR code.** · 0:19 **Preview direction is detected per block.** · 0:21 **Code stays left-to-right, even in RTL text.** | “In an RTL document, the preview detects each block’s direction — while code blocks always stay left-to-right. Switch the editor pane whenever you like; the preview follows the text.” | Hard cut to light theme. |
| **0:24–0:33** | **4. Diagrams, offline** | Light theme, split view, `mermaid-demo.md` open. Reveal the Mermaid flowchart block (scroll or type the closing fence). The diagram renders into its card; scroll to show the sequence diagram. Click **Copy** on one card. Do not open a browser. Optionally, before the render, show an offline state only if genuinely disconnected on the recording machine; never fake a network toggle. | 0:25 **Mermaid diagrams, rendered offline.** · 0:30 **No browser. No network. Embeds in HTML + PDF exports.** | “Mermaid diagrams render to SVG offline — no browser or network — and they travel with your HTML and PDF exports.” | Hard cut. |
| **0:33–0:41** | **5. A workspace that remembers** | Rapid but legible: press `Ctrl+N` to open a new tab, switch between two tabs with `Ctrl+Tab`, then toggle theme with `Ctrl+Shift+D` (light → dark, or dark → light). Switch to **Read** mode with `Ctrl+Shift+3`; the editor hides and the preview becomes the page. Maybe press `Ctrl+Shift+1` back to Write. Keep each action on screen for ~1 second. Avoid opening file dialogs or the title-bar menu (it is not the story, and menus can show local paths). | 0:34 **Tabs remember your drafts.** · 0:37 **Light and dark. Write, Split or Read.** · 0:39 **Export to HTML or PDF.** | “Tabs remember your drafts. Switch from Nordic night to daylight, or settle into Read mode. When the document is ready, export clean HTML or an A4 PDF.” | 120 ms dissolve to end card over a still of the Read preview. |
| **0:41–0:48** | **6. End card** | Deep Nordic-night background with a subtle static real screenshot of Eddora in Read mode on the right (dimmed slightly). Left: branding-board Eddora app icon (`visuals/assets/source/eddora-icon-512.png`) + wordmark. End-card text animates in gently (fade/slide 8 px, no bounce). Bottom small: “A product of Mimora Team” + official Mimora wordmark at height ~24 px. Hold at least 3 seconds. | **Write your own saga.** · **A calm Markdown editor for RTL and LTR writing.** · **Free for Windows, macOS & Linux** · **eddora.mimora.dev** · small: **A product of Mimora Team** | “Eddora is free for Windows, macOS and Linux. Write your own saga at eddora.mimora.dev. A product of Mimora Team.” | Fade to navy (0.4 s) or hold on end card for YouTube end screen. |

**Total runtime:** 48 seconds.

**Why this order:** it begins with the distinctive visual (Arabic RTL in Nordic night), teaches the basic editing loop while the UI is simple, then proves the headline feature with RTL code/tasks/tables, shows the delight feature (offline diagrams), closes on practical desktop confidence (tabs/themes/Read/export) and ends with a clear, quiet CTA plus the Mimora signature.

---

## 3. Voiceover script (optional but recommended)

Record a real human voice; no synthetic voice-over unless clearly disclosed and well-produced. Speak calmly, ~135–145 words per minute. Target ~105–110 words for 48 seconds with pauses.

> “Most Markdown editors feel at home in English. Eddora is built for both directions.
>
> Write in Markdown with the rendered page beside it. Lists continue as you type, and tasks can be checked right in the preview.
>
> In an RTL document, the preview detects each block’s direction — while code blocks always stay left-to-right. Switch the editor pane whenever you like; the preview follows the text.
>
> Mermaid diagrams render to SVG offline — no browser or network — and they travel with your HTML and PDF exports.
>
> Tabs remember your drafts. Switch from Nordic night to daylight, or settle into Read mode. When the document is ready, export clean HTML or an A4 PDF.
>
> Eddora is free for Windows, macOS and Linux. Write your own saga at eddora.mimora.dev. A product of Mimora Team.”

**Pronunciation notes:** Eddora = “eh-DOR-ah” (soft, even stress); Mimora = “mih-MOR-ah”; Mermaid = “mer-MAID”; RTL = “R-T-L”; LTR = “L-T-R”.

**If no voiceover:** keep the on-screen text and add gentle captions only. Music alone works; do not use a synthetic voice.

---

## 4. Recording requirements

### Build and environment

- Record with the **v1.6.0 release build** (or a build from the `v1.6.0` tag) so the video matches the download.
- Use a fresh temporary settings file so recording never shows personal recents, sessions, window size or direction preferences:
  ```powershell
  Copy-Item -Recurse resources\samples build\examples -Force
  $env:EDDORA_TEST_SETTINGS = "$env:TEMP\eddora-demo-video.ini"
  ```
  Remove the file before each take to reset state; close the app before editing it. Delete the temp file after recording; do not touch real `QSettings`.
- Use clean, synthetic demo documents only (no personal notes, customer names, secrets, local paths or browser tabs).
- Prepare tabs before recording:
  1. English clean demo doc (`welcome-en.md` or a short custom doc with a short bullet list and two unchecked tasks).
  2. Arabic RTL example (`welcome-ar.md`).
  3. `mermaid-demo.md` (use the sample in `docs/screenshots` if available, or a minimal flowchart + sequence diagram; make sure it renders).
- For take 2, ensure the editor pane is LTR before you start; for take 3, open the Arabic tab and let the editor header show **RTL** (use `--direction auto` or click the pill). Do not show “Copy diagnostics”, “Discussions” or other unreleased menu items; avoid opening the title-bar menu.
- Disable notifications (Windows Focus Assist / macOS Do Not Disturb), close chat/email apps, hide desktop icons, and turn off automatic updates.
- Use a clean desktop/background in case the capture includes window edges. The Eddora window is frameless; capture the app window at 1600×900 or 1920×1080 scaled to 1080p. Keep UI zoom at 100% (`Ctrl+0`).

### Capture settings

- **OBS Studio** (free, Windows/macOS/Linux) or equivalent, window/game capture of Eddora only.
- Base/resolution: 1920×1080 (record 2560×1440 / 60 fps if your machine allows, then export 1080p30).
- Export: MP4, H.264, 30 fps, 12–20 Mbps, AAC 192–320 kbps 48 kHz; sRGB; no VFR.
- Cursor: visible, slightly larger cursor or subtle click highlight; move slowly and deliberately. Avoid jitter and rapid circling.
- Typing: use real keystrokes at a readable pace (not paste). If you speed up a section in edit, keep it under 1.5× and add a small “sped up” note if timing is altered; better to pre-type part of the doc and type only the final short section live.
- Audio: record voice separately in a quiet room with a clean mic; de-noise lightly. Normalise to about −16 LUFS integrated; music bed −22 to −26 LUFS under voice. If no voice, music at about −18 LUFS.
- Captions: add a `captions.srt` with synced text and also burn in the short key phrases listed in the storyboard near the lower-left (above the app’s status bar).

### Editing

- Cut on action. Most transitions are hard cuts; use a 120 ms cross-dissolve only into/out of the end card.
- No animated fake screens, no 3D device renders, no zoom-punch every second, no memes.
- Add a small corner bug? No — keep the app clean. The brand appears in the app header and end card.
- On-screen text: Vazirmatn SemiBold (or Cormorant Garamond for the end-card brand line), ivory `#F7F6F1` on a subtle navy scrim `rgba(7,27,45,0.72)`; gold `#D4AF37` for a small rule/diamond only. Keep text ≥ 28 px at 1080p.
- End card: Eddora icon + “Eddora” (Cormorant Garamond), brand line, tagline, URL, then small Mimora wordmark. Use official assets only; preserve aspect ratios.

### Soundtrack direction

- Soft, unobtrusive ambient/neoclassical: warm piano or felt keys over a low pad, 70–80 BPM, no drums, no lyrics, no big riser or whoosh. Think “quiet morning writing room”, not “tech keynote”.
- Own or properly license the track; keep the license receipt. Avoid trending or copyrighted music.
- Subtle foley is optional (real keyboard clicks are already present); no loud click effects.

---

## 5. Publishing the video

1. Export `Eddora-PH-Demo-1080p.mp4` (and `captions.srt`).
2. Upload to YouTube (public or unlisted with embedding enabled). Title: **“Eddora — A calm Markdown editor for RTL and LTR writing (48s demo)”**. Do not set it as made-for-kids; disable comments only if you cannot moderate, though comments can be useful. Add description with UTM links:
   - Eddora: `https://eddora.mimora.dev/?utm_source=youtube&utm_medium=demo&utm_campaign=eddora_ph_2027_01`
   - Product Hunt launch page: `{{PRODUCT_HUNT_URL}}`
   - GitHub: `https://github.com/mimora-team/eddora`
   - “Eddora is a product of Mimora Team — https://mimora.dev”
3. Wait ~12 hours for YouTube processing before adding the URL to Product Hunt (Help Center: YouTube link troubleshooting). Product Hunt also accepts Loom, Arcade and Supademo if YouTube fails.
4. In Product Hunt, paste the video URL in the launch media area; verify it plays inline in preview and on mobile. Do not upload the raw MP4 directly unless the form explicitly supports it.
5. Keep a backup export and the clean project file with the campaign.

---

## 6. Manual production checklist

- [ ] Confirm v1.6.0 release build used for capture.
- [ ] Prepare clean demo docs and tabs; remove personal recents; use temporary `EDDORA_TEST_SETTINGS`.
- [ ] Record 3–4 takes per scene at 1080p/60 or 1440p/60; pick smooth, accurate actions.
- [ ] Record human voiceover (or decide on text-only).
- [ ] Edit to 45–50 seconds with captions and end card; verify no personal info or unreleased UI appears.
- [ ] Check on a phone: headline and key captions readable at small size.
- [ ] Upload to YouTube by **2027-01-08**; allow ≥12 hours processing; verify embed on Product Hunt by **2027-01-11**.
- [ ] Add video link to PH submission, maker comment (optional), X launch post and website press kit (when site is updated separately).
- [ ] Confirm Mimora wordmark appears only in the end card, small and official.

**This storyboard is a production blueprint; the video itself is not included in this package.**
