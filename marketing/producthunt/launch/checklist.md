# Launch checklist

**Launch:** Tuesday, 2027-01-26, 12:01 AM PT · **Baseline:** Eddora v1.7.0 · **Checklist prepared:** 2026-12-20
Use with [`timeline.md`](timeline.md) and [`product-hunt.md`](../submission/product-hunt.md). Check items only when they are truly done. Anything marked **GATE** must be settled before scheduling or announcing.

---

## A. Launch gates (must be resolved first)

- [ ] **GATE 1 – Publish the GPL-licensed release v1.7.0.** Target release date: **Tuesday, 5 January 2027**. The previous v1.6.0 binaries predate the GPL-3.0-or-later licence. Merge/publish v1.7.0 from the GPL branch, then confirm GitHub licence detection, README, site footer, About dialog, installer/AppStream metadata and release notes all show GPL-3.0-or-later and that the brand-asset carve-out is clear. Final check **2027-01-11**.
- [ ] **GATE 2 — Baseline confirmed as v1.7.0.** All download links use `/releases/latest` or the v1.7.0 tag. `CMakeLists.txt`, `src/main.cpp`, packaging metadata and website agree on 1.7.0, and `/releases/latest` resolves to v1.7.0 (not the pre-GPL v1.6.0).
- [ ] **GATE 3 - Released UI captures (resolved on release).** `feature/community-links` shipped in v1.6.0 and is included in v1.7.0. The version-bearing About/menu captures show the v1.6.0 version until the v1.7.0 release build refreshes them; refresh those captures after tagging v1.7.0. The 7 gallery images in `visuals/assets/gallery/` are the approved upload set and keep the focus on the writing workspace.
- [ ] **GATE 4 – Copy avoids unsupported claims.** Use the GPL-3.0-or-later open-source positioning only once the GPL-licensed release is live; keep brand assets separate under TRADEMARK.md; no “custom fonts/font picker”; no LaTeX/sync/mobile/plugins/AI; no “best/fastest/replaces Obsidian”; no claim of full CommonMark/GFM compliance. Qt/QML is not a headline.
- [ ] **GATE 5 — Date chosen.** Primary **Jan 26, 2027**; fallback **Feb 2, 2027** only if gates slip. No public announcement of a date until the launch page and downloads are verified.

---

## B. Preparation (Dec 20 – Jan 11)

> **Release step:** merge the approved GPL-3.0-or-later branch and publish **v1.7.0** on **Tuesday, 5 January 2027** (holiday-light prep before then). Verify the release workflow and landing-page deploy before completing the download and copy checks below.

### Product and downloads

- [ ] Download each v1.7.0 asset on a clean/separate machine or VM: Windows x64 installer, macOS arm64 DMG, macOS x64 DMG, Linux Flatpak, Linux AppImage.
- [ ] Confirm the website `https://eddora.mimora.dev/` loads, the hero CTA scrolls to the download section, and every download button resolves to the v1.7.0 asset (not an older release).
- [ ] Confirm `SHA256SUMS.txt` is present on the release and matches downloaded files.
- [ ] Smoke-test the core demo flow on a clean install: launch, open `welcome-en.md`, split view, type/list Enter, task toggle, open `welcome-ar.md`, switch editor direction, confirm code block stays LTR, Mermaid renders offline, tabs restore, light/dark toggle, Read mode read-only, HTML/PDF export.
- [ ] Write down exact install notes for Windows SmartScreen, macOS Gatekeeper (ad-hoc signed, not notarized), and Linux Flatpak command. Be ready to paste them in comments.
- [ ] Optional: code-sign/notarize before launch; if not done, do not describe installs as “warning-free”.

### Product Hunt account and page

- [ ] Maker has a **personal** Product Hunt account with real first + last name, clear photo, bio and **verified email**; complete profile with website and social links. No company account posting.
- [ ] Co-makers (only real contributors) have personal accounts and are added; nobody is added just for show.
- [ ] Product name: `Eddora` (6/40 chars).
- [ ] Tagline: `A calm Markdown editor for RTL and LTR writing.` (47/60).
- [ ] Description: the 500-character field copy in `submission/product-hunt.md`; recount in the form (measured 421 characters; limit 500).
- [ ] Product link: `https://eddora.mimora.dev/` (no link shortener).
- [ ] Pricing: `Free`.
- [ ] Launch tags/categories selected: Writing · Productivity · Open Source (max 3; choose nearest actual labels; select Open Source once the GPL-licensed release is live).
- [ ] "Company info → open source" checked once the GPL-licensed release is live; link https://github.com/mimora-team/eddora. X handle added: `@MimoraDev` (and maker `@r_amajd` if a separate field exists).
- [ ] Logo uploaded: `visuals/assets/thumbnail-240.png` (240×240, 29 KB, board-faithful vector-derived app icon). Looks sharp on both light and dark leaderboard backgrounds.
- [ ] Gallery uploaded in order 01 → 07 from `visuals/assets/gallery/`. Check crop/order on desktop and mobile.
- [ ] Alt text/captions entered if the form supports them (copy from `gallery-storyboard.md`).
- [ ] Demo video URL added once uploaded and processed; plays inline on desktop/mobile. If no video by Jan 8, launch without it rather than linking an unprocessed/private video.
- [ ] First comment pasted from `submission/maker-comment.md`; reads like a person; no upvote ask; links tested; character count under 5,000.
- [ ] Role set to **I made this** (maker).
- [ ] Page saved as draft or scheduled; scheduled date is **January 26, 2027** (or fallback Feb 2).
- [ ] If sharing the scheduled URL before launch, set the scheduled page to **Public** using the lock icon; otherwise keep it private and share the website.

### Assets and content

- [ ] Gallery assets visually checked: no clipping, wrong font, missing glyph, broken image, or local path/personal data.
- [ ] Video recorded/edited using only v1.7.0 UI; no unreleased menu items, no personal tabs/notifications, no unlicensed music; captions legible on mobile.
- [ ] Video uploaded by **Jan 15**; visibility public or embeddable unlisted; processed by Jan 22.
- [ ] X drafts prepared (5 posts in `social/x-campaign.md`) with alt text and UTM links; character counts checked after adding real links.
- [ ] Reddit drafts prepared; mod rules read manually in browser (rules could not be fetched automatically); only post where allowed and where you have genuine participation. Open-source communities (r/opensource, r/coolgithubprojects) are eligible only after the GPL-licensed release is live and their rules allow it.
- [ ] Show HN draft and first comment prepared; title under 80 chars; no upvote/comment ask.
- [ ] GitHub repository topics added (`markdown`, `markdown-editor`, `rtl`, `desktop-app`, `mermaid`, `writing`, etc.); About website uses https; welcome Discussion pinned.
- [ ] Tracking sheet created with baseline metrics from `launch/success-metrics.md`.
- [ ] Optional: privacy-friendly website analytics approved and installed in a separate change. Never add app telemetry.

---

## C. Pre-launch (Jan 12–25)

### Tue Jan 12
- [ ] Schedule Product Hunt launch for **Tue Jan 26** (within the 30-day window; all required fields complete).
- [ ] Verify scheduled page details after saving.
- [ ] Check website/download links one more time; confirm v1.7.0 is the latest release and GPL-3.0-or-later metadata is live.

### Jan 13–15
- [ ] Upload the demo video to YouTube by **Jan 15**; set title/description/UTM; confirm processing status by Jan 22. Add it to Product Hunt once ready.
- [ ] Send individual, personal notes to genuine contacts/testers who care about writing tools or RTL software. Tell them the date; invite them to try it if they want. No upvote asks, no mass messages.
- [ ] Read the live rules for any subreddit you plan to use; decide whether to ask moderators first. Drop any community that does not welcome maker posts.
- [ ] Spend 15–20 min/day on Product Hunt genuinely engaging in other launches/Forums (no Eddora pitches).

### Tue Jan 19
- [ ] Post X teaser (Post 1) around 9:00 AM PT with gallery card 03 (or 10–12 s clip) and alt text.

### Jan 20–22
- [ ] Verify the product-hunt page on desktop and mobile: images not cropped, video loads, links correct, name/tagline/description/tags right, maker comment reads naturally.
- [ ] Confirm the demo video plays publicly/embeddable by Jan 22; add it to the page if not already there.
- [ ] Prepare launch-day reply snippets (OS install help, GPL licence answer, RTL explanation, thanks) in your own words.
- [ ] Confirm coverage schedule for 00:00–06:00, 06:00–12:00, 12:00–18:00, 18:00–24:00 PT; share access to the launch page/dashboard.
- [ ] Capture the baseline metrics row on **Jan 25 evening**.

### Mon Jan 25
- [ ] Post X announcement (Post 2, “Tomorrow”) around 9:00 AM PT.
- [ ] Confirm the scheduled product is still set for **Jan 26** and all fields are saved.
- [ ] Dry-run the install/comment links from a non-logged-in browser and a phone.
- [ ] Rest; no scope changes. Set an alarm for go-live coverage.

---

## D. Launch day — Tuesday, Jan 26, 2027

### Before / at go-live (00:00–02:00 PT)
- [ ] 00:01 PT: Confirm the launch page is live (not stuck in review); if something looks wrong, use Product Hunt’s contact/help rather than panicking publicly.
- [ ] Verify logo, all 7 gallery images, video, description, tags, links, makers and pinned maker comment display correctly.
- [ ] Test the product link and download from the launch page; confirm it lands on the website with v1.7.0 and the GPL-3.0-or-later licence link works.
- [ ] Post launch-day X post (Post 3) from maker; quote from @MimoraDev with studio copy; pin maker post if useful.
- [ ] Post the immediate reply with direct download link + “I’m around all day” (see X campaign).
- [ ] Check comments every 5–10 minutes. Reply to every real comment specifically; thank people; ask a follow-up question.
- [ ] Do **not** ask anyone to upvote. If someone offers to help, say “try it and tell me what you think, or share it with someone who writes in both directions.”

### Morning (02:00–09:00 PT)
- [ ] 02:00–06:00: Check in once or twice; reply to Europe/Asia comments. Keep replies personal, not copy-paste.
- [ ] 06:00–09:00: US morning. Post/refresh launch-day X if it was not posted at go-live; share in at most **one** community where you are already active and rules allow, with a discussion-first angle.
- [ ] Check GitHub notifications, Discussions and issue forms; respond or acknowledge bugs with reproduction steps.

### Peak (09:00–17:00 PT)
- [ ] Stay present; reply to new comments within minutes where possible.
- [ ] Around 11:00–14:00 PT: Post the RTL follow-up on X (Post 4) with a 15-second clip or card 04. Only if there is a genuine new detail to add; do not spam.
- [ ] Update the FAQ reply bank if a question repeats; reply consistently and honestly.
- [ ] Log feedback in the tracking sheet: theme, OS, feature, sentiment, follow-up.
- [ ] Check download counts mid-day (GitHub release assets) and GitHub traffic if you have owner access; do not obsess over rank.
- [ ] If a critical bug appears: acknowledge it, provide a workaround, decide calmly whether a hotfix is warranted; do not ship untested code on launch day.

### Evening / close (17:00–23:59 PT)
- [ ] Cover US evening comments or check early next morning before midnight PT.
- [ ] No upvote requests, no vote trading, no purchased engagement, no arguing.
- [ ] At day end: record Product Hunt points/comments/rank if shown, GitHub downloads, stars, X clicks/replies, feedback count.
- [ ] Send a short **individual** thank-you to people who gave substantive feedback (not mass messages).
- [ ] Thank the community in a final reply/comment if appropriate; avoid claiming an award unless Product Hunt officially grants one.

---

## E. First week after launch (Jan 27 – Feb 2)

- [ ] **Wed Jan 27:** Publish Show HN around 6:00–9:00 AM PT and stay for comments; post RTL follow-up on X if not posted Jan 26.
- [ ] Submit to Peerlist Launchpad, Uneed and MicroLaunch across Jan 27–29; adapt copy; no vote asks.
- [ ] **Jan 28 or 29:** Post X thank-you/feedback request (Post 5).
- [ ] Reply to every Product Hunt comment on Jan 27–29 even after the leaderboard day ends.
- [ ] **Jan 29:** 72-hour metrics checkpoint; write down actuals vs targets.
- [ ] **Feb 2:** 7-day scorecard vs goals.
- [ ] Triage GitHub feedback into issues/labels; answer Discussions; fix only verified, safe problems with normal testing and release flow.
- [ ] Create AlternativeTo listing (mark licence accurately: GPL-3.0-or-later for the application code; brand assets under TRADEMARK.md).
- [ ] Send individual follow-ups to engaged users (only those who opted into conversation).
- [ ] Review whether any copy needs correction (e.g., if a repeated question reveals a confusing claim); update Product Page/site only through proper change process.

---

## F. Follow-up (Feb 3 – Feb 25+)

- [ ] Publish a brief launch retrospective (X thread / GitHub Discussion / Mimora note) with real numbers, top feedback themes and next steps.
- [ ] Ship a small tested follow-up release (e.g., v1.7.1) if feedback warrants it; update changelog, release notes and website; announce once.
- [ ] Collect opt-in testimonials with permission; never invent or edit user quotes misleadingly.
- [ ] Consider packaging/distribution projects separately: code signing/notarization, Winget, Homebrew Cask, Flathub eligibility, etc. Verify licence constraints first.
- [ ] Decide whether a future Product Hunt relaunch is justified by a major update (respect the relaunch rules; do not relaunch without substantive change).
- [ ] Archive final metrics sheet, comments log, screenshots and video; record lessons learned.

---

## G. Emergency quick reference

| Situation | Response |
| :--- | :--- |
| Launch page delayed / under review | Wait and check Product Hunt’s page/email; do not spam support. Tell X followers “Eddora is launching on Product Hunt today — link coming shortly; downloads are already live at eddora.mimora.dev.” |
| Download fails | Check GitHub release asset link; provide direct website link and OS-specific asset name; report if GitHub is down. |
| Windows/macOS warning confusion | Acknowledge: not code-signed/notarized yet; link release; give exact asset names; suggest Flatpak on Linux. |
| “Is it open source?” | Yes — application code is GPL-3.0-or-later; brand assets are Mimora Team trademarks under TRADEMARK.md. Confirm v1.7.0 is the current download before saying so. |
| Hostile or dismissive comment | Don’t argue. Thank them for the feedback, answer the substance once, and move on. |
| Bug report | Ask OS/version + repro steps; log it; offer workaround; do not promise a date you can’t keep. |
| Product Hunt rank is lower than hoped | Remember rank is not the only goal. Keep answering comments and engaging; the conversations and downloads are the outcome. |
| Someone offers to buy votes / “guaranteed launch” | Decline. Report/purchase nothing; it violates Product Hunt rules. |
