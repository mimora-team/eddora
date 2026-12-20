# Reddit campaign

**Prepared:** 2026-12-20 · **Launch:** 2027-01-26
**Critical note on rule checks:** Reddit blocked automated access from the research environment on 2026-12-20, so the current rule pages could not be retrieved programmatically. **Open each subreddit’s rules/sidebar and wiki in a browser before posting.** The guidance below reflects how these communities generally treat maker posts and flags where rules commonly vary; it is not a substitute for reading the live rules. If a subreddit does not allow self-promotion, do not post — ask the moderators via modmail first, or skip it.

**Universal rules for this campaign**

- One community at a time, days apart. Do not crosspost the same text to five subreddits on launch day.
- Always disclose that you are the maker and that Eddora is a product of Mimora Team.
- No vote requests, no “support us”, no referral/reward schemes, no alt accounts, no comment farming.
- Prefer a real discussion question over a product link. If a subreddit bans links in promotional posts, leave the link out of the post and let people ask.
- Read the rules on flair, account age/karma minimums, weekly promo threads and title formats. Some subreddits auto-remove first-time promoter posts.
- Eddora application code is GPL-3.0-or-later with brand assets under `TRADEMARK.md`; do not claim the licence in public posts until the GPL-licensed release (next tag after v1.7.0) is published. Open-source-only communities are eligible only once that release is live and their rules allow it.

---

## 1. Community shortlist

| Community | Why it is relevant | Self-promotion check / rule to verify | Recommended approach | Priority |
| :--- | :--- | :--- | :--- | :---: |
| [r/Markdown](https://www.reddit.com/r/Markdown/) | Core topical audience: people who write Markdown and care about parsers/editors. | Check sidebar rules on self-promo, surveys and “I made this” posts; many topic subs require disclosure and limit promotional links. If no promo rule is allowed, ask mods before posting. | Post a genuine workflow question about RTL/mixed-direction Markdown; mention Eddora in the body as the reason you’re asking; add the link only if rules allow. | **High** |
| [r/SideProject](https://www.reddit.com/r/SideProject/) | Built for makers sharing things they made; feedback-friendly. | Check rules for required flair, minimum account age/karma, and whether direct product links are allowed in the body or comments. | Use the ready launch/feedback post below. Include real screenshots and be specific about what feedback you want. | **High** |
| [r/software](https://www.reddit.com/r/software/) | General software discovery audience across Windows/macOS/Linux. | Strictly moderated. Check rules on self-promotion, “I made this” posts, monthly/weekly promo threads and title formats. Some periods require prior participation. | Ask mods whether a maker feedback post is welcome; if allowed, adapt the SideProject post with a plain title and no hype. | Medium |
| [r/technicalwriting](https://www.reddit.com/r/technicalwriting/) | Technical writers deal with RTL documentation, code samples and Markdown pipelines — a strong fit for the real problem Eddora solves. | Likely restricts promotional posts; check rules and weekly threads. Do not drop a link on a first visit. | Participate for 1–2 weeks, then post a discussion question about RTL docs/code samples. Only share Eddora if asked or if mods approve. | Medium (relationship-first) |
| [r/macapps](https://www.reddit.com/r/macapps/) | macOS users looking for focused desktop apps; Eddora ships arm64 and x64 DMGs. | Check rules on developer self-promotion, flair (“Developer”, “Free”), and disclosure. Some macOS subs require the app to be Mac-first or have a clear Mac feature. | Only post if the macOS build is tested and you disclose the ad-hoc/not-notarized status. Use a macOS-specific screenshot; do not hide the Gatekeeper prompt. | Medium–Low |
| [r/opensource](https://www.reddit.com/r/opensource/) | Open-source enthusiasts who value source, licence and transparency. | **Eligible once the GPL-licensed release is live.** Check rules on self-promo and launch posts; do not post before the GPL release is published. | After the GPL release, use the open-source draft below adapted to the community and link the repo/licence. | Conditional on GPL release |
| [r/coolgithubprojects](https://www.reddit.com/r/coolgithubprojects/) | Discovery for interesting GitHub repositories. | **Eligible once the GPL-licensed release is live.** Check rules on self-promotion and repository licences. | After the GPL release, share the repo with the open-source draft adapted to repo focus. | Conditional on GPL release |

**Communities to skip for launch**

- r/linux, r/Windows, r/writing, r/books, r/technology and large default subs: promotional links are usually unwelcome or removed, and new accounts are filtered. Build genuine participation first; do not use them as drive-by launch channels.
- r/Arabic, r/learn_arabic, r/Persian and similar language communities: Eddora is not a language-specific product, and these communities are not launch channels. Only participate there if you are a genuine member discussing writing tools; never drop a link as a drive-by.
- r/PKM / Obsidian / Typora / Zettlr communities: Eddora is adjacent, not a replacement; unsolicited promotion in a competitor’s community is unhelpful. Skip.

---

## 2. Draft 1 — r/Markdown (discussion-first, high priority)

**Title:** How do you handle RTL and mixed-direction documents in Markdown?

**Body:**

> Hi all — I'm Reza, a maker who spends a lot of time writing Markdown in both Arabic and English. I keep running into the same friction: alignment and punctuation drift in RTL paragraphs, code blocks get flipped when they sit inside an RTL document, and mixed-direction paragraphs need babysitting.
>
> I ended up building a desktop editor called Eddora around that workflow (free, offline, split preview). Before I decide what to improve next, I'd love to hear from people here:
>
> 1. If you write RTL or mixed-direction Markdown, what editor and workflow do you use today?
> 2. What breaks most often for you — lists, tables, code blocks, links, or something else?
> 3. Does a live preview that detects direction per block matter to you, or do you prefer source-only editing?
>
> Not trying to spam the sub — mods, happy to remove the mention if this isn't the right format. Screenshots of how Eddora handles it are in the comments.
>
> Eddora: https://eddora.mimora.dev/ · source/issues: https://github.com/mimora-team/eddora

**Suggested image:** `visuals/assets/gallery/03-bidirectional.png` (or raw `docs/screenshots/light-features-rtl.png`); include alt text.
**Comment to add after posting:** a single screenshot + short note: “For context, here's the preview with RTL prose and an LTR code block, task list and table. The preview detects each block; the editor pane can be switched manually. Feedback welcome — especially if something looks wrong to you.”
**Before posting:** verify whether r/Markdown allows product mentions/links in feedback posts. If not, remove the last two lines and share details only when asked.

---

## 3. Draft 2 — r/SideProject (launch/feedback post, high priority)

**Title:** I built Eddora — a calm desktop Markdown editor with RTL + LTR support and offline Mermaid diagrams

**Body:**

> Hi r/SideProject,
>
> I'm Reza, a maker at Mimora Team, an independent software studio. I've just released Eddora 1.7.0, a desktop Markdown editor for Windows, macOS and Linux.
>
> **What it is:** a focused split-view Markdown editor. Markdown source stays visible on one side; the rendered page is on the other. It is free to download and works completely offline — no account, no telemetry.
>
> **What's different:**
> - **RTL + LTR writing built in.** The preview detects direction for each block (headings, paragraphs, lists, quotes, tables), while you can switch the editor pane between RTL and LTR yourself. Code blocks always stay left-to-right, even inside Arabic or Persian text.
> - **Offline Mermaid diagrams.** Flowcharts, sequence diagrams and more render to SVG without a browser or network, and embed into HTML/PDF exports.
> - **A calm workspace.** Light/dark Nordic themes, bundled Vazirmatn/Cormorant Garamond/JetBrains Mono, multi-tab sessions that restore unsaved drafts, smart list continuation, clickable task checklists, HTML/PDF export.
>
> **What it isn't:** a vault, plugin platform or cloud sync app. It's deliberately a small editor for local Markdown files.
>
> **Honest caveats:** Eddora’s application code is free software under GPL-3.0-or-later, with Eddora’s brand assets covered by a separate Mimora Team trademark policy; Windows/macOS builds aren’t code-signed/notarized yet, so you may see a SmartScreen/Gatekeeper prompt; Linux Flatpak is the smoothest install. (Only use this line once the GPL-licensed release is live.)
>
> Downloads and details: https://eddora.mimora.dev/  
> GitHub (issues/Discussions are open): https://github.com/mimora-team/eddora
>
> I'd really value feedback on two things: (1) does the RTL/LTR behaviour feel natural if you write in either direction, and (2) what's missing for your day-to-day Markdown writing? I'll be in the comments.

**Suggested images:** gallery card 01 (hero) + card 03 (RTL proof) or raw screenshots; include alt text.
**Before posting:** check required flair (e.g., “I made this” / “Show & Tell”), minimum account age/karma, and whether links belong in the body or comments. Trim the link if the subreddit prefers comments.

---

## 4. Draft 3 — r/technicalwriting (relationship-first; do not post cold)

**Title:** How do you review RTL content and code samples in Markdown docs?

**Body:**

> Hi — I'm working on a Markdown editor and trying to understand how technical writers actually review right-to-left documentation alongside code samples.
>
> A few questions for people who ship docs in Arabic, Hebrew, Persian or other RTL languages:
>
> - Do you write source in RTL and embed LTR code blocks, or keep the whole doc LTR and mark sections?
> - What tools catch broken alignment, punctuation or mixed-direction lists before publishing?
> - When you preview a doc with RTL prose and LTR code, what do you check first — tables, code blocks, links, or headings?
>
> I built a small desktop editor called Eddora that tries to keep preview blocks in their own direction while forcing code LTR. I'm not posting it as a pitch — I'm here to learn what real docs teams need. If it's useful and the mods allow, I'm happy to share a screenshot in the comments.
>
> Thanks!

**Before posting:** read the subreddit rules and participate in at least a few genuine discussions first. Do not include a product link in the post; only share it if asked or if the rules explicitly allow it after mod approval. This is a research/relationship post, not a launch link.

---

## 5. Draft 4 - open-source post (eligible once the GPL-licensed release is live; verify community rules)

Use only after the GPL-licensed release (next tag after v1.7.0) is published and GitHub detects the GPL-3.0-or-later licence; check the subreddit rules first.

**Title:** Eddora – a calm desktop Markdown editor for RTL/LTR writing (now open source under GPL-3.0-or-later)

**Body (r/opensource; adapt for r/coolgithubprojects):**

> Hi all — I'm Reza, maker of Eddora at Mimora Team. Eddora is a desktop Markdown editor for Windows, macOS and Linux, and its application code is now open source under the GNU GPL v3.0 or later (brand assets remain Mimora Team trademarks under TRADEMARK.md).
>
> A few things it does:
> - split Markdown source + live preview
> - RTL/LTR support: per-block automatic preview direction, manual editor-pane direction, code blocks always LTR
> - offline Mermaid diagrams (no browser/WebView/network) embedded in HTML/PDF exports
> - multi-tab sessions with draft restore, list continuation, clickable tasks, light/dark themes
> - no account, no telemetry
>
> Repository: https://github.com/mimora-team/eddora  
> Website/downloads: https://eddora.mimora.dev/
>
> It's a small, focused editor — not a PKM/vault system. Issues and ideas are welcome. If you try it, I'd love feedback on the RTL/LTR workflow and the codebase structure. What would you want to see next in a Markdown editor like this?

**Before posting:** confirm the GPL-licensed release is published and GitHub detects GPL-3.0-or-later, read the subreddit rules, and keep the brand-asset carve-out clear (code is GPL; name/logo/visual identity remain Mimora Team trademarks). Do not post before the GPL-licensed release is live.

---

## 6. Comment response and safety notes

- **Reply to every real comment** with a specific answer, even if it is a criticism. If you do not know, say “I’ll test that and get back to you.”
- **Never** coordinate votes, ask people to upvote, share a link privately asking for “support”, or use a second account. Reddit communities detect this quickly and it can get the domain banned.
- **If a post is removed:** do not repost it. Message the moderators once, politely, ask what rule applied, and move on. A removed post is not a crisis.
- **If someone reports a bug:** ask for OS/version and minimal steps, and point to the bug report form or Discussions. Do not argue in public.
- **Measure what matters:** substantive comments and feedback, GitHub referrals/clones, downloads. Upvotes are not a goal here.
