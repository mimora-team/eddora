# Product Hunt submission

**Product:** Eddora · **Release baseline:** v1.7.0 · **Licence:** GPL-3.0-or-later (application code); brand assets under TRADEMARK.md · **Prepared:** 2026-12-20
**Rules verified against the Product Hunt Help Center Launch Guide (updated Nov–Dec 2026):** name up to 40 characters, tagline up to 60, description up to 500, logo up to 2 MB (recommended 240×240), at least one gallery image (recommended 1270×760; 3+ images strongly encouraged), up to 3 launch tags/categories, maker comment up to 5,000 characters, schedule from tomorrow up to 30 days ahead.

> **Release gate before publishing:** the repository now carries **GPL-3.0-or-later** and a separate brand policy in `TRADEMARK.md`. The currently published v1.6.0 binaries predate that change, so publish the planned **v1.7.0** release on **5 January 2027** (or before scheduling) and verify it before using the open-source copy below or describing downloadable builds as open source. See Gate 1 in [`../research/product-audit.md`](../research/product-audit.md).

---

## 1. Product name

**Eddora**

- 6 characters (limit 40).
- No tagline, emoji or “Editor” suffix in the name.
- One-word name; make sure the Product Hunt URL/slug resolves to Eddora.

## 2. Main tagline

**A calm Markdown editor for RTL and LTR writing.**

- 47 characters (limit 60).
- Says what it is (Markdown editor), the differentiator (RTL and LTR writing) and the feel (calm).
- Passes the Product Hunt test: name + tagline tells a newcomer exactly what the product does.
- Alternatives and the reason for this choice: [`../research/positioning.md`](../research/positioning.md#3-three-positioning--tagline-approaches).

**Brand line (not the tagline field):** Write your own saga.

## 3. Short product description (the Product Hunt description field)

**Eddora is a free, open-source desktop Markdown editor for Windows, macOS, and Linux. Write in RTL or LTR with a live preview that detects each block's direction, while code stays left-to-right. Enjoy multi-tab sessions that reopen where you left off, smart list continuation, clickable checklists, offline Mermaid diagrams, light and dark themes, and HTML/PDF export. No account, no telemetry, and no connection required.**

- 421 characters including spaces (limit 500).
- Every claim is verified in [`../research/product-audit.md`](../research/product-audit.md).

## 4. Full product description (long form — use on the Product Page, press kit, directory listings, or as a longer maker note; do not paste into the 500-character field)

### Write Markdown in every direction.

Eddora is a calm, open-source desktop Markdown editor for Windows, macOS, and Linux, built for people whose writing moves between right-to-left and left-to-right. It keeps Markdown source on one side and a live rendered page on the other, so you can write, check the reading experience and keep moving without leaving the document.

Most editors feel natural in English until an Arabic, Persian or Hebrew paragraph arrives. In Eddora, direction is part of the editor:

- **Automatic per-block preview direction.** Each heading, paragraph, list item, blockquote, table and diagram detects its own direction, so RTL and LTR blocks can sit naturally in the same document.
- **Manual editor direction.** Switch the editor pane between RTL and LTR whenever you choose. The surrounding interface stays fixed and readable; the preview always follows the text.
- **Code that stays LTR.** Code blocks and inline code remain left-to-right and left-aligned, even inside an RTL document. Syntax highlighting, a language label and one-click copy are included.
- **Typography that understands both scripts.** Vazirmatn is bundled for Arabic/Persian prose and UI, Cormorant Garamond for LTR display headings, and JetBrains Mono for code. Fonts work offline.

### A focused workspace, not a knowledge base

- **Split view with live Markdown styling.** Headings, emphasis, inline code, links and dark code cards are styled right in the editor while Markdown markers stay visible.
- **Smart lists and tasks.** Press Enter to continue bullet, numbered or task lists at the same indentation; click a checkbox in the preview to toggle the matching task in the Markdown source.
- **Tabs that remember.** Open several documents in tabs; the next launch restores your tabs, including unsaved drafts. Clean file tabs reload from disk.
- **Offline Mermaid diagrams.** Fenced `mermaid` blocks render to crisp SVG flowcharts, sequence diagrams and more without a browser, WebView or network connection. Diagrams embed in exports.
- **HTML and PDF export.** Export a single self-contained HTML file with inline paper styling and embedded images/diagrams, or an A4 PDF with per-block direction, bundled fonts, highlighted code and diagrams.
- **Nordic light and dark themes.** Deep-blue Nordic night or warm ivory daylight; the preview is always a calm ivory-paper sheet.
- **Community and diagnostics.** The title-bar menu and About dialog link to GitHub Discussions, bug reports and feature requests, and **Copy diagnostics** copies a privacy-safe environment summary (version, OS, architecture, Qt, theme, view mode and editor direction) without document content or file paths.
- **Practical desktop details.** Adjustable splitter, line wrap, 11–24 px zoom, scroll sync, unsaved-changes guard, keyboard shortcuts reference and remembered window state.
- **Private by default.** No account. No telemetry. No network needed to write. Raw HTML in Markdown is escaped and link schemes are allow-listed.

### Free for Windows, macOS and Linux

Download Eddora v1.7.0:

- **Windows 10/11 (x64):** installer from the GitHub release.
- **macOS (Apple silicon or Intel):** separate arm64 and x64 DMG files.
- **Linux (x86_64):** Flatpak bundle (recommended) or portable AppImage.

The Windows installer and macOS builds are not commercially code-signed/notarized yet, so SmartScreen or Gatekeeper may ask for confirmation; release notes and the website explain this plainly.

No account is needed to write. Eddora is free software under the GNU General Public License, version 3 or later (`GPL-3.0-or-later`); see [`LICENSE`](https://github.com/mimora-team/eddora/blob/main/LICENSE). The Eddora name, logo and visual identity are brand assets covered by [`TRADEMARK.md`](https://github.com/mimora-team/eddora/blob/main/TRADEMARK.md). Source code, issue tracker and Discussions live on GitHub.

**Links:** Website https://eddora.mimora.dev/ · GitHub https://github.com/mimora-team/eddora · Discussions https://github.com/mimora-team/eddora/discussions · Changelog https://github.com/mimora-team/eddora/blob/main/CHANGELOG.md

*Eddora is a product of Mimora Team (https://mimora.dev), an independent software engineering studio.*

---

## 5. Relevant Product Hunt topics / launch tags

Product Hunt currently allows **up to 3 launch tags/categories per launch** (Help Center: “Add launch tags (required, up to 3)” and “up to 3 categories”). Five relevant candidates are listed here; choose the first three unless the live form uses different names.

| Rank | Topic / tag | Why it fits | Select? |
| :---: | :--- | :--- | :--- |
| 1 | **Writing** | The core job: drafting and reading Markdown documents. | Yes |
| 2 | **Productivity** | Desktop writing tool; lists, tabs, checklists, export. | Yes |
| 3 | **Open Source** | Application code is GPL-3.0-or-later (publish the GPL-licensed release first); fits the community and source-available positioning. | Yes |
| 4 | **Developer Tools** | Markdown with code blocks, LTR code, Mermaid diagrams, technical writers. | Alternate |
| 5 | **Desktop Apps** | Native-style desktop app for Windows, macOS and Linux. Use if available and if one of the above is not offered. | Alternate |

In the live submission form, search the exact tag labels as they exist on Product Hunt and keep the three most accurate. Do not add AI, No-Code, or Web3 tags.

---

## 6. Suggested maker introduction

**For the maker bio / “About the maker” line (short):**

> Reza Alizadeh Majd — maker of Eddora at Mimora Team, an independent software engineering studio. I care about calm interfaces, careful typography and desktop tools that work offline.

**Longer version (if a field allows 2–3 sentences):**

> I’m Reza, the maker of Eddora at Mimora Team. I build thoughtful desktop software and care about typography, quiet interfaces and tools that get out of the way. Eddora began with a simple goal: make Markdown feel just as natural in right-to-left languages as it does in English.

**Co-makers:** add only people who actually contributed to Eddora, each with a complete personal Product Hunt profile (real name, photo, bio). Confirm their handles before scheduling. Do not use a company account to post; Product Hunt requires a personal account with a verified email.

---

## 7. Suggested links and calls to action

| Where | Label / CTA | URL |
| :--- | :--- | :--- |
| Product URL (submission field) | Visit Eddora | https://eddora.mimora.dev/ |
| Primary download CTA | Download Eddora free | https://eddora.mimora.dev/#download |
| GitHub repository | Source & issues | https://github.com/mimora-team/eddora |
| Latest release | Download v1.7.0 | https://github.com/mimora-team/eddora/releases/latest |
| Community | Ask a question / share a workflow | https://github.com/mimora-team/eddora/discussions |
| Feedback | Report a bug | https://github.com/mimora-team/eddora/issues/new?template=bug_report.yml |
| Feedback | Request a feature | https://github.com/mimora-team/eddora/issues/new?template=feature_request.yml |
| Security | Private vulnerability report | https://github.com/mimora-team/eddora/security/advisories/new |
| Changelog | What’s new | https://github.com/mimora-team/eddora/blob/main/CHANGELOG.md |
| Parent brand | Mimora Team | https://mimora.dev/ |
| Studio X | @MimoraDev | https://x.com/MimoraDev |
| Maker X | @r_amajd | https://x.com/r_amajd |

**Link hygiene**

- Use the website as the Product Hunt product link: it is the clearest place to download and learn.
- Add UTM parameters to links you control so you can measure clicks without app telemetry, for example:  
  `https://eddora.mimora.dev/?utm_source=producthunt&utm_medium=launch&utm_campaign=eddora_ph_2027_01&utm_content=maker_comment`
- Product Hunt asks you **not to use link shorteners** in the submission. Use full URLs.
- Replace `{{PRODUCT_HUNT_URL}}` in social copy only after the launch exists. For a scheduled launch, open the scheduled page, select the lock icon and choose **Public** if you want to share the link before launch (Help Center: “How to share a scheduled launch”).
- Never ask for upvotes. Ask people to try Eddora, leave a comment or share what they think.

---

## 8. Other submission fields (ready to fill)

| Field | Value / instructions |
| :--- | :--- |
| Pricing | **Free** |
| Promo code | None (no paid plan to discount; leave empty) |
| Video / demo | Paste the demo video link once recorded and processed (see [`../video/storyboard.md`](../video/storyboard.md)). YouTube must be public or embeddable; allow ~12 hours after upload for processing. Loom, Arcade and Supademo are accepted alternatives if YouTube fails. |
| Launch tags | Writing · Productivity · Open Source (up to 3; see section 5) |
| Gallery images | Upload in order from [`../visuals/assets/gallery/`](../visuals/assets/gallery/). Use all seven if the form allows; if the form enforces a lower cap, keep **01, 03, 05, 07** first, then 02, 04, 06. |
| Logo | [`../visuals/assets/thumbnail-240.png`](../visuals/assets/thumbnail-240.png) (240×240 PNG, ~29 KB, board-faithful app icon) |
| Role | **I made this** (maker) |
| Makers | Reza Alizadeh Majd (@ramajd) + any actual co-makers |
| Company info — open source | **Check** once the GPL-licensed release is published; link https://github.com/mimora-team/eddora. |
| Company info — X | @MimoraDev (studio) and the maker’s personal handle if a field allows it |
| Shoutouts | Optional; only honest ones for tools actually used and permitted by Product Hunt’s format. Do not mention Qt/Qt/QML as a shoutout unless there is a suitable Product Hunt product page and it adds value. |
| First comment | Paste from [`maker-comment.md`](maker-comment.md) |
| Demo (optional) | A clickable walkthrough is optional; Product Hunt recommends it but does not require it. Skip unless someone can build a genuine, working walkthrough before launch. |

---

## 9. Character-limit verification

| Field | Copy | Characters | Limit | Status |
| :--- | :--- | ---: | ---: | :--- |
| Name | Eddora | 6 | 40 | OK |
| Tagline | A calm Markdown editor for RTL and LTR writing. | 47 | 60 | OK |
| Description | Full short description in section 3 | 421 | 500 | OK |
| Maker comment | Primary version in [`maker-comment.md`](maker-comment.md) | Recount after GPL paragraph | 5,000 | OK |
| Launch tags | 3 tags + 2 alternates/conditional | 3 selected | 3 | OK |
| Gallery | 7 images, 1270×760 each | 7 | at least 1, 3+ encouraged | OK |

Re-check these in the live Product Hunt form; limits can change.

---

## 10. Open-source status and release gate

The repository now carries the GNU GPL v3.0 or later in `LICENSE` and the separate brand policy in `TRADEMARK.md`. The primary copy above already uses the open-source positioning.

**Before using that copy publicly:** publish the planned **Eddora v1.7.0** release from this branch on **5 January 2027** (or before scheduling). The currently published v1.6.0 binaries predate the licence change and must not be described as GPL-licensed. Once v1.7.0 is live:

- Check the “open source” box in Company info and link https://github.com/mimora-team/eddora.
- Select the **Open Source** launch tag alongside Writing and Productivity.
- Keep the Eddora name, logo and visual identity framed as Mimora Team brand assets under `TRADEMARK.md`; the GPL covers the application code, not the brand.
- Use the open-source answer in [`faq.md`](faq.md), the GPL paragraph in [`maker-comment.md`](maker-comment.md), the Show HN text in [`../social/other-channels.md`](../social/other-channels.md), and the open-source Reddit drafts after verifying each community’s rules.
- Mention **GPL-3.0-or-later**, not MIT/Apache/public domain, and do not imply the brand assets are relicensed.
