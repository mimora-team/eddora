# Eddora — Product Hunt launch package

**Prepared:** 2026-12-20 · **Updated:** roadmap rescheduled for the GPL release · **Launch baseline:** Eddora **v1.7.0**, planned GPL-3.0-or-later release on **Tuesday, 2027-01-05** (published v1.6.0 predates the licence change) · **Licence:** application code **GPL-3.0-or-later** (`LICENSE`), brand assets under `TRADEMARK.md`
**Recommended launch:** **Tuesday, January 26, 2027**, live at **12:01 AM Pacific Time** on Product Hunt
**Product:** [Eddora](https://eddora.mimora.dev/) · **Maker:** [Mimora Team](https://mimora.dev/) · **Repository:** [mimora-team/eddora](https://github.com/mimora-team/eddora)

---

## 1. At a glance

| Item | Decision |
| :--- | :--- |
| **Selected positioning** | *The calm, bidirectional Markdown editor for the desktop.* Built for multilingual writers, students and technical authors who move between RTL and LTR text. |
| **Final Product Hunt tagline** | **A calm Markdown editor for RTL and LTR writing.** (47/60 characters) |
| **Brand tagline (unchanged)** | Write your own saga. |
| **Short description** | 421/500 characters — see [`submission/product-hunt.md`](submission/product-hunt.md). |
| **Product Hunt topics/tags** | Writing · Productivity · Open Source (5 candidates ranked; PH allows up to 3). |
| **Launch day / time** | Tuesday, 2027-01-26 at 12:01 AM PT (08:01 UTC / 09:01 CET / 11:31 Tehran). Fallback: 2027-02-02. |
| **Visuals** | 1 product thumbnail (240×240) + **7 gallery images** (1270×760) built from real app captures. **Ready to upload.** |
| **Demo video** | 48-second storyboard + voiceover script + recording spec. **Not recorded — manual task.** |
| **Primary CTA** | “Download Eddora free” → https://eddora.mimora.dev/ · Product Hunt launch link placeholder: `{{PRODUCT_HUNT_URL}}`. |

---

## 2. Read these gates before publishing

Full evidence is in [`research/product-audit.md`](research/product-audit.md). These are the findings that changed the brief, and every one of them matters.

1. **Open source under GPL-3.0-or-later — release gate on 5 January 2027.** The repository now carries the GNU GPL v3.0 or later in `LICENSE`, with Eddora name/logo/visual identity kept as Mimora Team brand assets under `TRADEMARK.md`. Primary copy in this package uses the open-source positioning and GPL-3.0-or-later. **Publish Eddora v1.7.0 on Tuesday, 5 January 2027 (or before scheduling) and verify it before announcing that copy.** The published v1.6.0 binaries predate the licence change and must not be described as GPL-licensed.
2. **Launch baseline is v1.7.0 (planned 5 January 2027); the current public latest is pre-GPL v1.6.0.** All links use `/releases/latest` or the v1.7.0 tag once it exists. Confirm `/releases/latest` resolves to v1.7.0 and every platform asset is published before scheduling or announcing.
3. **Community links and Copy diagnostics shipped in v1.6.0 and carry into v1.7.0.** The title-bar menu and About dialog link to GitHub Discussions, bug reports and feature requests and include **Copy diagnostics**. Refresh the version-bearing About/menu captures from the v1.7.0 release build (the current captures show v1.6.0) as part of release prep. The seven-card launch gallery still focuses on the core writing story.
4. **Typography claims are accurate (resolved).** Eddora bundles Vazirmatn, Cormorant Garamond and JetBrains Mono, with 11–24 px text zoom and no font picker. Copy says “bundled typography” / “bundled fonts”, never “custom typography” or “custom fonts”.
5. **Installers are unsigned / not notarized.** The FAQ, maker comment and checklist handle the Windows SmartScreen / macOS Gatekeeper prompts honestly. Linux Flatpak is the smoothest install.
6. **The website has no analytics.** Website traffic is not measurable unless privacy-friendly analytics are added in a separate approved change. App telemetry is intentionally absent and stays absent. See [`launch/success-metrics.md`](launch/success-metrics.md).

Also verified: platform scope is Windows x64, macOS arm64/x64, Linux x86_64 (no mobile/ARM Linux); GitHub Discussions + issue forms + SUPPORT/SECURITY are live on `main`; repo topics are empty; baseline is 0 stars, 0 forks, 0 open issues and 6 app-asset downloads on release day.

---

## 3. Launch strategy summary

**Objective:** introduce Eddora as a distinctive calm desktop Markdown editor, attract its first international users, collect honest feedback and give Mimora appropriate visibility as the maker — without hype, unsupported claims or vote-chasing.

**Strategy in five moves**

1. **Lead with a clear category and one sharp difference.** “A calm Markdown editor for RTL and LTR writing” tells a newcomer what Eddora is and why it exists. The visual story leads with a real Arabic RTL split-view screenshot, then proves the detail: RTL prose, LTR code, tasks, tables and diagrams in one real document.
2. **Show the real app, not mockups.** All seven 1270×760 gallery cards are built from authentic v1.7.0 captures (one new Write-mode capture was made with the app’s own `--screenshot` flag). A 48-second demo film is scripted to show real interactions: typing/split preview, RTL direction control, LTR code, offline Mermaid, tabs/themes/Read mode, end card.
3. **Make Mimora a quiet signature.** Eddora is always the headline. Mimora appears as “A product of Mimora Team” in gallery card 07, a top-right micro-label, the maker comment, the video end card and the final boilerplate — using the official wordmark, never redrawn.
4. **Launch on a prepared weekday and earn attention honestly.** Recommended date **Tue Jan 26, 2027** (live 12:01 AM PT), after publishing the GPL-licensed **v1.7.0** release on **Jan 5** and recovering from the New Year holiday. Schedule on **Jan 12**. If v1.7.0 is not live and verified by Jan 11, use the **Feb 2** fallback. Warm up by participating genuinely on Product Hunt for 15–20 minutes a day before launch. On launch day, answer every comment, ask for feedback never upvotes, and split coverage across PT/US/EU/Tehran-friendly hours.
5. **Extend with a few relevant channels, then turn interest into use.** X runs five posts (teaser → tomorrow → live → RTL follow-up → thank-you/feedback); Reddit is discussion-first and only where rules and genuine participation allow; Show HN runs the day after launch; Peerlist/Uneed/MicroLaunch and AlternativeTo extend discovery. Measure downloads by OS, GitHub activity, X clicks and opt-in feedback — and label every estimate honestly because there is no app telemetry.

**Why this niche:** competitors are strong but split between WYSIWYG editors (Typora, MarkText), distraction-free drafting (ghostwriter, iA Writer), PKM/note systems (Obsidian, Joplin) and academic workbenches (Zettlr). Eddora’s realistic place is the focused split-view desktop editor that handles **mixed RTL/LTR writing and offline diagrams** properly, with no vault, account, plugin setup or browser. See [`research/competitors.md`](research/competitors.md) and [`research/positioning.md`](research/positioning.md).

---

## 4. Deliverables index

### Strategy and research
- [`research/product-audit.md`](research/product-audit.md) — verified facts, rejected claims, launch gates, baseline metrics, sources.
- [`research/competitors.md`](research/competitors.md) — Obsidian, Typora, MarkText, Zettlr, ghostwriter, iA Writer, Joplin; positioning, audiences, strengths, Product Hunt links to verify, realistic niche.
- [`research/positioning.md`](research/positioning.md) — brand understanding, positioning statement, **three tagline approaches**, selected approach and rationale, messaging hierarchy, tone, objection handling.
- [`research/mimora-brand.md`](research/mimora-brand.md) — Mimora introductions, relationship, placement plan, visual relationship, reusable boilerplate.

### Product Hunt submission
- [`submission/product-hunt.md`](submission/product-hunt.md) — name, tagline, short description (500-char field), long description, five topics with three selected, maker introduction, links/CTAs, field-by-field instructions, character verification and GPL open-source activation notes.
- [`submission/maker-comment.md`](submission/maker-comment.md) — primary pinned comment with the GPL open-source paragraph, shorter alternative, reply bank and release-gate note.
- [`submission/faq.md`](submission/faq.md) — 20+ ready answers covering licence, platforms, RTL, fonts, Markdown scope, Mermaid, export, install warnings, support and Mimora.

### Visuals
- [`visuals/visual-direction.md`](visuals/visual-direction.md) — creative direction, palette, typography, thumbnail spec, gallery overview, status and do/don’t.
- [`visuals/gallery-storyboard.md`](visuals/gallery-storyboard.md) — purpose, headline, supporting copy, screenshot source, layout, dimensions, production instructions and alt text for all 7 cards.
- [`visuals/build_gallery.py`](visuals/build_gallery.py) — reproducible Pillow generator (reads only repo assets; supersamples 2× then downsamples).
- [`visuals/assets/README.md`](visuals/assets/README.md) — provenance, rebuild command and usage rules.
- **Delivered assets (ready to upload):**
  - [`visuals/assets/thumbnail-240.png`](visuals/assets/thumbnail-240.png) (240×240, 29 KB — board-faithful vector-derived icon)
  - [`visuals/assets/thumbnail-512.png`](visuals/assets/thumbnail-512.png) (512×512, 64 KB, press copy)
  - [`visuals/assets/source/eddora-icon-512.png`](visuals/assets/source/eddora-icon-512.png) (512×512 icon master copied from `resources/icons/eddora-512.png`)
  - [`visuals/assets/gallery/01-hero-workspace.png`](visuals/assets/gallery/01-hero-workspace.png)
  - [`visuals/assets/gallery/02-split-workspace.png`](visuals/assets/gallery/02-split-workspace.png)
  - [`visuals/assets/gallery/03-bidirectional.png`](visuals/assets/gallery/03-bidirectional.png)
  - [`visuals/assets/gallery/04-direction-control.png`](visuals/assets/gallery/04-direction-control.png)
  - [`visuals/assets/gallery/05-mermaid-offline.png`](visuals/assets/gallery/05-mermaid-offline.png)
  - [`visuals/assets/gallery/06-themes-typography.png`](visuals/assets/gallery/06-themes-typography.png)
  - [`visuals/assets/gallery/07-offline-mimora.png`](visuals/assets/gallery/07-offline-mimora.png)
  - Source capture for card 07: [`visuals/assets/source/write-mode-light.png`](visuals/assets/source/write-mode-light.png) + [`write-mode-demo.md`](visuals/assets/source/write-mode-demo.md).
  - Repository icon master used by the thumbnail and gallery headers: [`visuals/assets/source/eddora-icon-512.png`](visuals/assets/source/eddora-icon-512.png).

### Video
- [`video/storyboard.md`](video/storyboard.md) — 48-second scene-by-scene storyboard, voiceover script, recording environment, capture/export settings, transitions, soundtrack direction, end CTA, publishing and manual checklist. **Video not produced.**

### Social and communities
- [`social/x-campaign.md`](social/x-campaign.md) — five ready posts with character counts, alt text, UTM links, account roles, timing, reply bank, measurement.
- [`social/reddit-campaign.md`](social/reddit-campaign.md) — community shortlist with rule-check warnings, ready discussion/launch drafts, GPL open-source drafts (verify rules and publish the GPL release first) and safety notes.
- [`social/other-channels.md`](social/other-channels.md) — Show HN post + first comment, GitHub repo topics/Discussions, Peerlist, Indie Hackers, Uneed, MicroLaunch, AlternativeTo, technical content ideas, packaging channels, Mimora network, hard no list.

### Launch operations
- [`launch/timeline.md`](launch/timeline.md) — recommended date reasoning, time-zone table, phases from Dec 20 to Feb 25+, conversion and feedback playbook.
- [`launch/checklist.md`](launch/checklist.md) — gates, prep, pre-launch, hour-by-hour launch day, first week, follow-up, emergency quick reference.
- [`launch/success-metrics.md`](launch/success-metrics.md) — baseline, commit/good/stretch goals, vanity vs meaningful, data sources, honest “new users” method, scorecard template, guardrails.

---

## 5. Completed vs. manual work

### Completed in this package
- Repository, code, release, licence and website audit.
- Competitor and positioning research with source links.
- Complete Product Hunt submission fields and verified character limits.
- Maker comment, FAQ and reply bank.
- Seven real-screenshot gallery images at 1270×760 + 240×240 thumbnail, generated reproducibly with the branding-board app icon; all repository icon references (app icons, favicons, OG image, screenshots, landing previews, Linux launcher) were also aligned with the branding board in the follow-up brand-icon pass.
- Mimora brand integration copy, placement plan, official wordmark usage and boilerplate.
- Demo video storyboard, voiceover script and recording/publishing specification.
- X, Reddit, Show HN and other-channel plans with ready copy.
- Launch timeline, daily/hourly checklist, success metrics and scorecard.

### Remaining manual tasks (cannot be completed from the repository alone)
1. **Publish the GPL-licensed release v1.7.0 on 5 January 2027 (Gate 1).** The licence branch carries GPL-3.0-or-later and `TRADEMARK.md`; merge, version-bump, tag and verify v1.7.0 before scheduling or using the open-source copy. Do not describe v1.6.0 binaries as GPL-licensed.
2. **Confirm the rescheduled launch date and schedule it** - recommend Jan 26, 2027 (fallback Feb 2); schedule in Product Hunt on Jan 12 (personal account with verified email).
3. **Create/complete Product Hunt account and page** — upload logo, 7 gallery images, paste copy/comment, add makers, pricing Free, tags (Writing, Productivity, Open Source), check page on desktop/mobile. Open source box checked once the GPL-licensed release is live; link the repository.
4. **Record, edit and upload the demo video** - storyboard is ready; upload by Jan 15, allow ~12h processing, add URL to Product Hunt by Jan 22.
5. **Manual verification in browsers** — Product Hunt product pages for competitor metrics and Reddit subreddit rules were blocked from automated fetching on 2026-12-20. Verify those links/rules manually before relying on them. Also verify the scheduled page, download links, and X character counts with the real links inserted.
6. **Optional but recommended: test on clean OS environments** — confirm Windows/macOS/Linux installs and note exact prompts. Sign/notarize only if desired and feasible before launch.
7. **Optional: add repository topics and tidy the GitHub About URL** — topics currently empty; change `http://` website to `https://`; pin welcome Discussion if needed.
8. **Optional: privacy-friendly website analytics** — separate approved change if website traffic is a required KPI; never add app telemetry.
9. **Execute the campaign** — publish X posts, post in allowed communities as an active participant, answer every comment on launch day, log feedback and metrics, send individual thank-yous, follow up the first week/month.
10. **Post-launch updates** — ship tested improvements, publish retrospective, consider distribution packages (Winget/Homebrew/Flathub/AUR) as separate projects with eligibility checks.

---

## 6. Key dates

| Date | Milestone |
| :--- | :--- |
| **Sun Dec 20, 2026** | Package ready and roadmap rescheduled around the GPL release |
| Dec 21–22 | Review/approve the GPL-3.0-or-later licence branch |
| Dec 23 – Jan 3 | Holiday-light window: optional video recording, draft Product Hunt page, account/community prep |
| Mon Jan 4 | Go/no-go #1 for the 5 January GPL release |
| **Tue Jan 5, 2027** | **Publish Eddora v1.7.0 under GPL-3.0-or-later**; monitor release/page workflows and verify licence metadata |
| Jan 5–11 | Verify v1.7.0 downloads; record/upload video (YouTube by Jan 15); update PH draft; go/no-go #2 on Jan 11 |
| **Tue Jan 12** | **Schedule Product Hunt launch for Jan 26** |
| Jan 13–15 | Contacts, community rules, final prep; video uploaded by Jan 15; verify playback by Jan 22 |
| Tue Jan 19 | X teaser (Post 1, 9:00 AM PT) |
| Mon Jan 25 | X announcement (“Tomorrow”); final checklist; baseline metrics |
| **Tue Jan 26** | **Launch day** — live 12:01 AM PT (08:01 UTC / 09:01 CET / 11:31 Tehran); launch-day X post; reply to every comment |
| Wed Jan 27 | Show HN; RTL follow-up on X; secondary launch platforms spread Jan 27–29 |
| Thu/Fri Jan 28–29 | Thank-you + feedback post; 72-hour metrics check |
| Tue Feb 2 | 7-day scorecard vs goals |
| Feb 3 – Feb 25+ | Retrospective, small tested follow-up release if warranted, directory listings, 30-day review |

---

## 7. Recommended next steps (this week)

1. **Approve the licence branch and ship v1.7.0 on 5 January 2027:** the licence and brand policy are applied in the repository; tag/publish v1.7.0 before scheduling or using the open-source copy. Do not describe v1.6.0 binaries as GPL-licensed.
2. **Confirm Jan 26, 2027** (fallback Feb 2) and block launch-day coverage (especially 00:00–02:00 and 06:00–14:00 PT).
3. **Review the three taglines** in [`research/positioning.md`](research/positioning.md) and approve “A calm Markdown editor for RTL and LTR writing.” + “Write your own saga.” as the brand line.
4. **Smoke-test the v1.7.0 downloads** after the GPL release is published on clean Windows/macOS/Linux environments; fix only real blockers through the normal dev workflow.
5. **Review this GPL-updated package** (licence copy, tags and tone), then schedule the Product Hunt page and video recording slots.

---

## 8. Verification notes

- **Claims:** every feature in the primary copy was checked against `README.md`, `CHANGELOG.md`, `qml/Theme.qml`, `qrc`/sources, v1.7.0 release notes/assets and live website; the GPL-3.0-or-later licence and `TRADEMARK.md` brand policy are in the repository plan and take public effect with the v1.7.0 release; v1.6.0 binaries predate them. Unverified/mismatched claims were removed or flagged in [`research/product-audit.md`](research/product-audit.md).
- **Product Hunt rules (verified 2026-12-20):** name ≤40, tagline ≤60, description ≤500, maker comment ≤5,000, logo 240×240 recommended / 2 MB, gallery 1270×760 recommended / 1 minimum / 3+ encouraged, up to 3 launch tags/categories, schedule 1–30 days ahead, go-live 12:01 AM PT, personal accounts only, no vote asks/incentives/bots.
- **Character counts:** tagline 47/60; description 421/500; maker comment 2,526/5,000; all five X posts under 280 weighted characters (counts in [`social/x-campaign.md`](social/x-campaign.md)).
- **Gallery assets:** all seven are exactly 1270×760 PNG, 159–288 KB (headers use the board-faithful dark app icon from `resources/icons/eddora-512.png`); thumbnail is 240×240 PNG, 29 KB; the icon master is copied from the board-faithful repository icon and the official Mimora wordmark is used at preserved aspect ratio.
- **Scope:** launch package files live under `marketing/producthunt/`. A follow-up brand-icon alignment updated `resources/icons/` (SVG masters plus PNG/ICO/ICNS rasters), `site/assets/` icons/screenshots/OG image, `docs/screenshots/`, `docs/landing-preview/` and `packaging/linux/dev.mimora.eddora.png`; no application C++/QML logic was changed. Existing product screenshots and site media were refreshed from the rebuilt v1.6.0 app with the new icon and will be refreshed again for v1.7.0 (About dialog and version-bearing captures) during release prep. The package will ship as part of the v1.7.0 launch.
- **Research limitations:** Product Hunt product pages and Reddit rule pages could not be fetched programmatically on 2026-12-20; related links are marked for manual verification and no unverified votes/launch outcomes/rule guarantees were stated.

### Primary external sources
- Product Hunt Launch Guide (articles 1–8, updated Nov 2026): https://help.producthunt.com/en/collections/19793093-launch-guide
- Product Hunt Featuring Guidelines: https://help.producthunt.com/en/articles/9883485-product-hunt-featuring-guidelines
- Product Hunt Community Guidelines: https://help.producthunt.com/en/articles/3615694-community-guidelines
- Product Hunt “Can I ask my community to upvote?”: https://help.producthunt.com/en/articles/484935-can-i-ask-my-community-friends-family-to-upvote-a-product
- Product Hunt YouTube troubleshooting: https://help.producthunt.com/en/articles/11869741-youtube-link-troubleshooting
- Hacker News Show HN guidelines: https://news.ycombinator.com/showhn.html
- Eddora website: https://eddora.mimora.dev/ · GitHub: https://github.com/mimora-team/eddora · v1.7.0: https://github.com/mimora-team/eddora/releases/tag/v1.7.0
- Mimora: https://mimora.dev/ · official brand assets: https://github.com/mimora-team/website
