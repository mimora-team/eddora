# Mimora brand integration

**Purpose:** introduce Mimora naturally as Eddora’s maker without letting the parent brand overshadow the product.

---

## 1. Short Mimora introduction (ready to use)

### 10 words

Mimora is an independent software engineering studio behind Eddora.

### 25 words

Mimora Team is an independent software engineering studio that builds thoughtful software for complex engineering challenges. Eddora is one of its products. Wisdom meets engineering.

### 50 words

Mimora Team is an independent software engineering studio. Inspired by Mimir, the keeper of wisdom, it designs and builds thoughtful software for complex engineering problems — from systems and distributed architectures to cross-platform desktop applications. Eddora, a calm desktop Markdown editor, is a Mimora product. https://mimora.dev

### 100 words (press boilerplate ending)

Mimora Team is an independent software engineering studio guided by a simple idea: “Wisdom meets engineering.” It works across systems programming, networks and distributed systems, performance, backend platforms, industrial software, GPU/media and cross-platform applications, with Qt and C++ among its tools. Mimora takes its name and emblem from Mimir, the Norse keeper of wisdom, and the Well of Wisdom — a symbol of curiosity and continuous discovery. Eddora, its calm desktop Markdown editor, is a product of Mimora Team. Studio: https://mimora.dev · GitHub: https://github.com/mimora-team · X: https://x.com/MimoraDev

---

## 2. The Mimora–Eddora relationship

| Question | Answer |
| :--- | :--- |
| Who makes Eddora? | Mimora Team, an independent software engineering studio. |
| Who owns the Eddora brand? | Mimora Team; Eddora is a product of Mimora Team. |
| Is Mimora a co-brand on every screen? | No. Eddora is the product and the lead brand. Mimora is the endorser/maker signature. |
| What should the audience see first? | Eddora’s name, icon, tagline and the writing experience. |
| Where does Mimora appear? | Gallery card 7, gallery header microline, maker comment, video end card, About window, website footer, copyright and press boilerplate. |
| Is Eddora a Mimora service or client project? | No. It is a product made by the studio. Present it as “a product of Mimora Team”, not as a consulting engagement. |
| Is Mimora open source? | Do not make open-source claims about the Mimora studio itself. Eddora’s application code is GPL-3.0-or-later, while the Eddora name, logo and visual identity remain Mimora Team brand assets covered by `TRADEMARK.md` (never imply the brand assets are GPL-licensed). |

**One-line relationship statement**

> Eddora is a calm desktop Markdown editor, designed and maintained by Mimora Team, an independent software engineering studio.

**Why this framing works**

- It gives Eddora a credible origin (“built by an engineering studio”) without making the launch about the studio.
- It matches the existing product surfaces: the Eddora website footer already says “A product of” beside the official Mimora wordmark; the About dialog carries “© 2026 Mimora Team. A Mimora product.”
- It leaves room for Mimora to introduce Eddora to its own audience later without rebranding Eddora.

---

## 3. Placement plan

| Surface | Mimora presence | Exact treatment |
| :--- | :--- | :--- |
| **Product Hunt gallery** | Subtle, consistent signature | Header microline “A PRODUCT OF MIMORA TEAM” on gallery cards; final card (07) ends with “A PRODUCT OF” + official Mimora wordmark + `mimora.dev · eddora.mimora.dev`. |
| **Product Hunt page** | Maker credit, not headline | Product name is “Eddora”. Maker role is personal account of the maker (Mimora Team members added as makers only if they helped build it). Company info / extra links may include Mimora’s site and GitHub org. |
| **Maker introduction** | One clear sentence | “I’m Reza, the maker of Eddora at Mimora Team, an independent software engineering studio.” |
| **Maker comment** | Origin story, one line | Mention that Eddora is built at Mimora Team and that the studio cares about craft; do not write a studio pitch or list services. |
| **Demo video** | End card only | Last 1.5–2 seconds: small official Mimora wordmark beside “A product of Mimora Team”. Narration may say it once. Do not open with Mimora. |
| **X / Twitter** | Shared by @MimoraDev, credited at the end | Launch posts are written in Eddora’s voice. The studio account can repost/quote or write one line: “Our studio’s Markdown editor is live on Product Hunt today.” Use `@MimoraDev` only in the credit line. |
| **Reddit / HN / directories** | Disclosure only | “I’m the maker; Eddora is a product of Mimora Team, an independent software studio.” No Mimora marketing links beyond the studio credit unless relevant. |
| **Website / GitHub / release notes** | Already present | Keep the existing footer, About and copyright consistent. Do not add a large Mimora banner to the Eddora landing page. |
| **Press kit / boilerplate** | Last sentence or short section | Use the reusable company description above. |

---

## 4. Visual relationship between Eddora and Mimora

Both brands share a deep navy + warm ivory foundation, so they feel related without being identical.

| Token | Eddora | Mimora | Note |
| :--- | :--- | :--- | :--- |
| Primary dark | Nordic Blue `#0B2D4B` | Midnight `#071321` | Both deep ink-blue; Eddora is slightly brighter. |
| Paper / light | Ivory Cream `#F7F6F1` | Ivory `#F1EBDD` | Both warm, paper-like neutrals. |
| Secondary blue | Fjord Blue `#4A7CA6` | Blue `#378DBB` / silver `#A9B6C2` | Eddora’s blue is quieter/greyer; Mimora’s is cooler/brighter. |
| Accent | Rune Gold `#D4AF37` | No gold; blue accent | Gold belongs to Eddora only. |
| Display type | Cormorant Garamond (serif) | Manrope (geometric sans) | Eddora is literary; Mimora is technical/precise. |
| Body / UI type | Vazirmatn; JetBrains Mono for code | Inter; JetBrains Mono for code | Both use JetBrains Mono as their technical note. |
| Symbol | Serif E crossed by a quill in a rounded square | Mimir / Well of Wisdom ripples | Different marks; keep clear space around both. |

### Rules

- **Use official assets only.** The Mimora wordmark used in gallery card 07 is the approved `site/assets/mimora/wordmark-dark.webp` copied from https://github.com/mimora-team/website (not redrawn, stretched, recolored or cropped). The Eddora icon used in the launch thumbnail and gallery headers is the board-faithful `resources/icons/eddora-512.png` (copied by `build_gallery.py` to `marketing/producthunt/visuals/assets/source/eddora-icon-512.png`); the bundled `resources/icons/eddora-icon-*.svg` masters and site icons share the same design.
- **Keep aspect ratios.** Never stretch or squash either wordmark.
- **Use the right tone variant.** On the navy gallery background, use the light/silver Mimora wordmark (`wordmark-dark.webp`); on ivory surfaces, use the dark navy wordmark (`wordmark-light.webp`).
- **Keep hierarchy clear.** Eddora icon + wordmark sit at the top-left of every gallery card; the Mimora line is small, right-aligned, and mono-spaced. The final card’s Mimora block is at the bottom and never competes with the headline.
- **Do not use the Eddora gold on Mimora’s wordmark.** Do not place the Mimora emblem inside the Eddora icon or merge the two marks into a new logo.
- **Do not add Mimora to the Product Hunt product name, thumbnail or tagline.** “Eddora” is the product; the thumbnail is the Eddora icon alone.
- **Voice:** Eddora speaks calmly about writing; Mimora speaks about engineering craft when it speaks. In Eddora launch copy, Mimora gets one sentence, not a paragraph of services.

---

## 5. Reusable boilerplate

### About Eddora (25 words)

Eddora is a calm desktop Markdown editor for Windows, macOS and Linux, built for RTL and LTR writing with live preview, offline Mermaid diagrams and HTML/PDF export.

### About Eddora (50 words)

Eddora is a calm desktop Markdown editor for Windows, macOS and Linux. It pairs Markdown source with a live rendered preview and treats right-to-left and left-to-right writing as equally normal. Tabs restore drafts, Mermaid diagrams render offline, and no account or telemetry is required. Free to download; a product of Mimora Team.

### About Mimora (short)

Mimora Team is an independent software engineering studio. “Wisdom meets engineering.” It builds thoughtful software for complex problems across systems, networks, performance, backend and cross-platform applications. Eddora is a Mimora product. https://mimora.dev

### Copyright line

© 2026 Mimora Team. Application code licensed under GPL-3.0-or-later; Eddora brand assets covered by TRADEMARK.md. Eddora is a product of Mimora Team (https://mimora.dev).

---

## 6. Sources and official assets

- Mimora website: https://mimora.dev/ (services, approach, about, contact; studio handles @MimoraDev and GitHub).
- Mimora website repository (official brand assets): https://github.com/mimora-team/website
- Local approved Mimora derivative used on Eddora surfaces: `site/assets/mimora/wordmark-dark.webp` and `wordmark-light.webp`; see `site/assets/mimora/README.md` for the provenance note (“Do not redraw, stretch, recolor or crop”).
- Eddora brand board: `docs/Eddora Nordic App Branding Board.png`; tokens in `qml/Theme.qml`.
