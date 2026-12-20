# Other launch and distribution channels

**Prepared:** 2026-12-20 · **Principle:** fewer, relevant channels done properly — never mass posting, paid votes, fake reviews or copy-paste blasts.

Each channel below is optional and ranked by fit. Verify current submission rules on the day; these platforms change often. Product Hunt remains the centre of launch week; these channels spread the story before and after it.

---

## 1. Priority order

| Order | Channel | Type | When | Effort | Why |
| :---: | :--- | :--- | :--- | :---: | :--- |
| 1 | **Product Hunt** | Launch platform | **Tue 2027-01-26** | High | Main event. See [`../submission/product-hunt.md`](../submission/product-hunt.md). |
| 2 | **Hacker News — Show HN** | Technical community | Wed Jan 27 or Thu Jan 28, morning PT | Medium | High-intent desktop/developer audience; good feedback on offline/Mermaid/RTL engineering. |
| 3 | **GitHub repo hygiene & Discussions** | Owned community | Before launch / ongoing | Low | Topics are currently empty; add discoverability topics and keep Discussions welcoming. |
| 4 | **Peerlist Launchpad** | Secondary launch platform | Launch week (Jan 26–29) | Low | Maker/design/tech audience; free listing; good supplementary traffic. |
| 5 | **Indie Hackers** | Founder community | Launch week or `+3` days | Medium | Feedback and honest build story; not a pure link drop. |
| 6 | **Uneed** | Launch directory | Launch week | Low | Discovery listing; free tier; verify queue/paid options. |
| 7 | **MicroLaunch** | Indie launch platform | Launch week | Low | Small but relevant indie audience; free listing. |
| 8 | **AlternativeTo** | Software directory | Week after launch | Low | People actively search “alternative to Obsidian/Typora”. Listing survives long after launch day. |
| 9 | **dev.to / Hashnode technical note** | Content | 1–3 weeks after | Medium | Share a real engineering lesson (RTL block layout or offline Mermaid rendering) with a soft product mention. |
| 10 | **Packaging & awesome lists** | Distribution | Ongoing | Medium | Winget/Homebrew/Scoop/AUR, Flathub and awesome-markdown only when eligibility and effort make sense. |

---

## 2. Hacker News — Show HN

**Guidelines (verified 2026-12-20):** https://news.ycombinator.com/showhn.html — Show HN is for something you made that people can run/try; the title must begin with “Show HN”; don’t post landing pages or fundraisers; don’t ask friends to upvote or comment; be around to discuss. New features/upgrades are generally not substantive enough for Show HN.

**Fit:** Eddora is a real desktop app people can download and try - a valid Show HN. HN rewards honesty and technical specificity over marketing. Once the GPL-licensed release is live, say plainly that Eddora’s application code is free and open source under GPL-3.0-or-later (brand assets remain Mimora Team trademarks under TRADEMARK.md); before that release, do not call the current v1.6.0 binaries open source; the planned GPL-licensed release is v1.7.0 on 5 January 2027.

**Timing:** Submit on **Wednesday Jan 27 or Thursday Jan 28, 2027, around 6:00–9:00 AM PT** (14:00–17:00 UTC). Do not post the same day as Product Hunt; give launch day full attention. Stay available for at least 3–4 hours to answer comments.

**Title (≤80 characters — verify in the form):**

> Show HN: Eddora – a desktop Markdown editor for RTL and LTR writing

**URL field:** https://eddora.mimora.dev/

**First comment (post immediately after submitting):**

> Hi HN — I'm Reza, maker of Eddora at Mimora Team.
>
> I built Eddora because Markdown editors tend to feel natural in English and awkward the moment an RTL script enters the document: alignment drifts, code blocks flip, mixed-direction paragraphs need babysitting. Eddora is a desktop editor for Windows, macOS and Linux that keeps Markdown source and a live preview side by side, and treats bidirectional writing as a normal part of the editor.
>
> A few implementation notes for anyone curious:
> - The parser tags each heading, paragraph, list item, quote, table and diagram with its own direction from the first strong directional letter. QML renders each block with its own mirroring; code and table cells opt out to stay LTR.
> - Fenced code lines are explicitly left-to-right/left-aligned in both the editor (QTextDocument block formats) and preview (LTR marks, layout mirroring disabled).
> - Mermaid diagrams render to SVG offline through bundled beautiful-mermaid/elkjs on QJSEngine, with web fonts stripped and Nordic colours inlined. No browser/WebView/network.
> - It's built with Qt 6 / QML (I know HN likes implementation details). Tabs restore unsaved drafts in QSettings; HTML export embeds local images as base64; PDF export uses QTextDocument/QPdfWriter on A4.
> - Free software under the GNU GPL v3.0 or later (application code; see LICENSE and TRADEMARK.md). The source is on GitHub at https://github.com/mimora-team/eddora. Windows/macOS builds aren't notarized/code-signed yet; Linux Flatpak is the smoothest install.
>
> Download and screenshots: https://eddora.mimora.dev/ · repo: https://github.com/mimora-team/eddora
>
> I'd especially value feedback on the RTL/LTR block-direction approach, the offline Mermaid integration, and anything that breaks on your machine. I'll be around to answer questions.

**Do not:** ask HN users to upvote/comment on Product Hunt, post the same link repeatedly, or argue with criticism. If feedback reveals a bug, acknowledge it and follow up in the thread/GitHub.

---

## 3. GitHub repository and Discussions

**Current state:** repository topics are empty (add them before launch); Discussions are enabled with a pinned welcome announcement; issue forms, `SUPPORT.md` and `SECURITY.md` exist on `main`; in-app community links plus **Copy diagnostics** ship in v1.6.0 and v1.7.0; and application code is GPL-3.0-or-later in v1.7.0 (target release **5 January 2027**), with brand assets under `TRADEMARK.md`. Do not describe the earlier v1.6.0 binaries as GPL-licensed.

**Before launch (manual, no app code changes):**

1. Add repository topics to improve discovery: `markdown`, `markdown-editor`, `rtl`, `ltr`, `mermaid`, `desktop-app`, `writing`, `productivity`, `qt`, `qml`. Keep the first eight product-facing; implementation topics are secondary. (GitHub repo → About → Topics.)
2. Confirm the About website is `https://eddora.mimora.dev/` (currently `http://`).
3. Pin the existing welcome Discussion if not already pinned.
4. Add a short “Eddora 1.7.0” note to Discussions when launching? Use an Announcement post only once, with real release highlights and an invitation for feedback. Do not spam multiple categories.
5. Optional: add a `good first issue` label or a couple of clearly scoped documentation issues if you want contributors — only if you have bandwidth to respond.

**During launch week:**

- Point help questions to Q&A, ideas to Ideas, bugs to the issue form, security to private advisories.
- Reply to every Discussion/issue promptly; tag verified bugs with labels.
- Do not use GitHub Discussions for vote solicitation or duplicate posts.

---

## 4. Secondary launch platforms

These amplify Product Hunt; they do not replace it. Keep the same factual copy but adapt the tone to each community. Never post to all of them in the same hour or copy-paste identical promotional text without context.

### Peerlist Launchpad

- **URL:** https://peerlist.io/launchpad
- **Why:** Maker/design/tech community with a launch feed and weekly leaderboards; projects get real eyes from product people.
- **Check on the day:** account requirements, project/launch submission form, whether a launch must be scheduled, and rules on asking for votes (Peerlist has its own voting norms — follow them; never ask for upvotes).
- **What to post:** The Product Hunt launch copy and 2–3 gallery cards, with a note that Eddora is free for Windows/macOS/Linux and what feedback you want.
- **Timing:** Launch week (Jan 26–29). One launch only.

### Indie Hackers

- **URL:** https://www.indiehackers.com/
- **Why:** Founders and indie makers give honest product/positioning feedback; good for a transparent build story.
- **Check:** group rules on self-promotion and link sharing; post in the relevant product/feedback group, not as a bare link.
- **What to post:** A milestone post: what Eddora is, who it is for, one thing learned building it (e.g., why RTL block direction was harder than expected), what is still in progress (code signing), and one specific feedback question. You may mention the GPL-3.0-or-later licence once the GPL-licensed release is live. Link in context, not a hard pitch.
- **Timing:** Launch week or 2–3 days after; answer every reply.

### Uneed

- **URL:** https://www.uneed.best/
- **Why:** Curated launch directory for new tools; listings can bring steady discovery beyond launch day.
- **Check:** free listing vs paid boost/queue; current requirements for screenshots, description and pricing field. Only pay for extras if the audience/analytics justify it; the free listing is enough for launch.
- **What to post:** Tagline, short description, logo, 3–5 real screenshots, website link, pricing “Free”.

### MicroLaunch

- **URL:** https://microlaunch.net/
- **Why:** Indie launch platform with a small, relevant maker audience; low effort.
- **Check:** free vs paid options and launch rules. Do not pay for engagement or votes.
- **What to post:** Same factual copy, logo, screenshots and direct download link.

### Directories — AlternativeTo and similar

- **AlternativeTo:** https://alternativeto.net/ - people search for alternatives to Obsidian, Typora, MarkText and similar tools. Create a listing for Eddora with accurate description, licence ("GPL-3.0-or-later" once the GPL-licensed release is live; brand assets remain Mimora Team trademarks), platforms and screenshots. Check submission/moderation rules; listings may take time to appear.
- **SaaSHub:** https://www.saashub.com/ — optional listing. Verify current submission requirements; do not pay for “featured” placement unless it is clearly useful.
- **Avoid:** low-quality “submit your startup” farms, paid backlink schemes, Fiverr-style “Product Hunt promotion” gigs, or directories that promise upvotes. They attract bots and can hurt credibility.

---

## 5. Technical content (optional, week 2–4)

One well-written engineering note can keep attracting the right audience long after launch day. Write it as a real lesson, not an ad:

- **Idea A:** “Keeping code left-to-right inside an RTL Markdown document” — how per-block direction flags, Qt LayoutMirroring, LTR marks and code block formats fit together; what broke and how it was tested.
- **Idea B:** “Rendering Mermaid diagrams offline in a Qt desktop app” — bundled beautiful-mermaid/elkjs on QJSEngine, stripping web fonts/CSS, patching arrowheads for Qt SVG, fallbacks.
- **Idea C:** “Designing Nordic night and daylight for a Markdown editor” — palette tokens, ivory paper preview, contrast on code blocks.

Publish on dev.to, Hashnode or the Mimora site if a blog exists (use canonical URLs). Mention Eddora in the first paragraph and link to the website once. These posts also give future users something to find when they search for the problem. Not required for launch week.

---

## 6. Packaging and distribution (after launch, not launch-day promotion)

These are long-term distribution improvements. They require repo/package changes outside the scope of this marketing package, so treat them as follow-up tasks with their own review and testing.

| Channel | Link | Notes |
| :--- | :--- | :--- |
| **Homebrew Cask** | https://github.com/Homebrew/homebrew-cask | Useful for macOS users; requires a stable download URL, versioned DMGs, checksums and adherence to Cask rules. Not notarized builds may still work but read Cask policy. |
| **Winget** | https://github.com/microsoft/winget-pkgs | Windows package manager manifest; requires versioned installer URL and SHA256; submit after a release is stable. |
| **Chocolatey** | https://community.chocolatey.org/ | Community package; verify distribution licence allows it. |
| **Scoop** | https://scoop.sh/ | Bucket manifest; simple for CLI-savvy Windows users. |
| **AUR** | https://aur.archlinux.org/ | Arch user repository package (AppImage or built from source); check packaging rules and current licence. |
| **Flathub** | https://docs.flathub.org/docs/for-app-authors/submission | Eddora already ships a standalone Flatpak bundle, but Flathub lists apps for system-wide discovery. Check licence/distribution compatibility and sandboxing requirements first; submission is a PR-based review. Do not promise “available on Flathub” until accepted. |
| **Awesome lists** | e.g. https://github.com/mundimark/awesome-markdown | Submit a PR only after the GPL-licensed release is live, if Eddora meets the list’s criteria and contribution guide. Never spam multiple lists at once. |

---

## 7. Owned channels (Mimora network)

- **@MimoraDev on X:** quote/repost the maker’s launch post; one studio-voice post is enough. See [`x-campaign.md`](x-campaign.md).
- **Maker’s personal network:** send individual notes to people who genuinely care about writing tools or RTL software. No mass BCC email, no mass DMs, no asking for upvotes. Ask them to try it and share honest feedback.
- **Mimora website:** once Eddora is launched, adding a products/work section linking to Eddora is a sensible separate website change. It was deliberately not done in this package because the brief restricts changes to the landing page/site. Use the approved Mimora wordmark and link to https://eddora.mimora.dev/ when approved.
- **Email signature / GitHub org profile:** optional low-key links to Eddora; keep them accurate.
- **Existing users / beta testers:** if there are people who tested Eddora before launch, tell them the date and share the launch link. Do not ask for upvotes; invite them to comment if they have real feedback.

---

## 8. Hard no list

- Paid upvotes, vote-exchange groups, bots, fake accounts, purchased reviews or “Product Hunt launch packages”.
- Mass DMs, scraped email lists or copy-paste messages to strangers.
- Posting the same link to many subreddits/Discords/Slacks the same day.
- Creating fake “independent” reviews or asking friends to pose as users.
- Faking testimonials, user counts, “as seen in” logos or awards.
- Listing Eddora as GPL/open source before the GPL-licensed release is published, or implying the Eddora brand assets are GPL-licensed.
- Using unreleased branch features or misleading screenshots in any channel.
