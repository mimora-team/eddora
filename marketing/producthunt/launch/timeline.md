# Launch strategy and timeline

**Prepared:** 2026-12-20 (Sunday)
**Recommended launch:** **Tuesday, 2027-01-12**, live at **12:01 AM Pacific Time** on Product Hunt
**Fallback date:** Tuesday, 2027-01-19 (only if launch gates slip)
**Platform baseline:** Eddora v1.6.0, released 2026-12-20

---

## 1. Recommended date and why

Product Hunt’s current guidance (Launch Guide, updated November 2026):

- A launch goes live at **12:01 AM Pacific Time** on the scheduled date and runs for that full day until midnight PT.
- You can schedule from **tomorrow up to 30 days ahead**; each person can hunt up to 2 launches per day.
- “There’s no magic weekday that guarantees a top spot.” Weekdays usually bring more traffic and more competition; weekends are quieter on both fronts. Pick a day you are fully prepared and present.
- Launching is free; a personal account with a verified email is required; company/brand accounts cannot post. Featuring is an editorial decision, not a checklist.

**Recommendation:** **Tuesday, January 12, 2027**. It is the first clean, non-holiday Tuesday far enough after the New Year for B2B/consumer attention to return, and it gives three full weeks to fix the launch gates (especially publishing the GPL-licensed release), test downloads and produce the demo video. Avoid launching on Dec 22–Jan 5 while offices are closed and New Year campaigns compete; avoid launching on a Friday or weekend if you can staff a weekday launch.

### Time zones for go-live

| PT (UTC−8) | UTC | ET (UTC−5) | CET (UTC+1) | Tehran (UTC+3:30) | Phase |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **00:01** | **08:01** | **03:01** | **09:01** | **11:31** | **Launch goes live** |
| 02:00 | 10:00 | 05:00 | 11:00 | 13:30 | Early Europe/Asia morning check |
| 06:00 | 14:00 | 09:00 | 15:00 | 17:30 | US East Coast morning begins |
| 09:00 | 17:00 | 12:00 | 18:00 | 20:30 | US morning peak / Europe evening |
| 12:00 | 20:00 | 15:00 | 21:00 | 23:30 | US midday peak |
| 14:00 | 22:00 | 17:00 | 23:00 | 01:30 (+1 day) | US afternoon |
| 17:00 | 01:00 (+1) | 20:00 | 02:00 (+1) | 04:30 (+1) | US evening |
| 23:59 | 07:59 (+1) | 02:59 (+1) | 08:59 (+1) | 11:29 (+1) | Launch day closes |

- A Tehran/CET-based team can be online at go-live (late morning) and through the US morning/early afternoon (evening local). Plan a later shift or early next-morning check for the US evening window (17:00–23:59 PT) so comments do not sit overnight; if only one person is available, a reply at 21:00 PT (08:30 Tehran next day) and again at 06:00 PT is better than none.
- Product Hunt’s dashboard shows position, points and comments; check it periodically but prioritise conversations over rank.

---

## 2. Phase-by-phase plan

### Phase 0 — Decisions and launch gates (Dec 20–22)

| Date | Action | Owner | Output |
| :--- | :--- | :--- | :--- |
| **Sun Dec 20** | Read this package; confirm the GPL-3.0-or-later licence and `TRADEMARK.md` branch is ready to release. Decide launch date **Jan 12** or fallback **Jan 19**. | Mimora/Maker | Decision recorded in README/checklist. Do not schedule or announce open-source copy until the GPL-licensed release is published. |
| Dec 20–21 | Confirm launch baseline is **v1.6.0** (not v1.3.0). Smoke-test the v1.6.0 downloads on clean Windows, macOS and Linux environments. | Maker | Download verification notes; any blocker logged. |
| Dec 21 | Create/refresh the maker’s **personal** Product Hunt account (real name, photo, bio, verified email). If co-makers exist, ask them to do the same. Do not use a company account. | Maker | Product Hunt profile ready. |
| Dec 21–22 | Set up a simple tracking sheet with baseline metrics (see [`success-metrics.md`](success-metrics.md)). Add UTM link conventions. | Maker | Baseline snapshot saved. |
| Dec 22 | Review the GPL licence/brand-policy work, merge/publish the next tagged release (for example v1.7.0) from the GPL branch, and verify README, site, About dialog, installer/AppStream metadata and GitHub licence detection. Keep the v1.6.0 binaries clearly distinguished as pre-GPL. | Mimora | Gate 1 closed. |

**Go/no-go check for Phase 0:** the GPL-licensed release must be live before scheduling or using open-source copy. If it is not published by **Jan 4**, move the launch to **Jan 19** and keep working. Never publish contradictory licence claims.

---

### Phase 1 — Prepare and warm up (Dec 23–Jan 4; light holiday schedule)

| Window | Action | Notes |
| :--- | :--- | :--- |
| Dec 23–27 | **Light social warm-up only.** Spend 15–20 minutes on Product Hunt commenting genuinely on other launches and reading Forums. Do not pitch Eddora in other people’s launches. | Relationships before launch are the main “growth hack” Product Hunt recommends. |
| Dec 28–31 | **Polish launch surfaces.** Verify the website loads fast and all download buttons resolve to v1.6.0. Add repository topics on GitHub. Check README/docs for claims; use only v1.6.0 released-UI screenshots. Finalise demo document and capture scenes for the video. | No app source/site edits in this marketing task; any real fixes go through the normal dev-qa-release workflow. |
| Jan 2–3 | **Record the demo video** per [`../video/storyboard.md`](../video/storyboard.md). Export 1080p. Upload to YouTube (public/unlisted embeddable) by **Jan 8** so processing completes. | Manual task. Use temporary `EDDORA_TEST_SETTINGS`; no personal data. |
| Jan 3–4 | **Draft the Product Hunt page** using [`../submission/product-hunt.md`](../submission/product-hunt.md). Upload logo (`thumbnail-240.png`) and gallery images 01–07. Paste the maker comment draft. Add makers. Do **not** schedule until required fields are complete and QA’d. | Save as draft. |
| Jan 4 | **Go/no-go review.** Verify the GPL-licensed release assets are live, GitHub/website licence metadata show GPL-3.0-or-later, video is uploaded/processing, copy character counts/gallery order are correct and there is no personal info. If all green, schedule for Jan 12. If not, choose Jan 19. | If green, proceed to Phase 2. |

**Community warm-up (daily, 15–20 minutes from now until launch):** follow Product Hunt’s advice to “get involved early.” Upvote launches you genuinely like, leave specific useful comments, browse Forums. Do not mention Eddora unless directly relevant and allowed; never drop links on other launches. This builds a real profile and a sense of the community’s norms.

---

### Phase 2 — Pre-launch (Jan 5–11)

| Date | Action | Detail |
| :--- | :--- | :--- |
| **Tue Jan 5** | **Schedule the launch in Product Hunt for Tue Jan 12** (within the 30-day window; all required fields complete). Re-open and verify. | Scheduling early lets Product Hunt review the page and gives you the pre-launch dashboard/link. You can still edit or change the date. |
| Jan 5, ~9:00 AM PT | Post **X teaser #1** (see [`../social/x-campaign.md`](../social/x-campaign.md), Post 1). | Link to website; do not ask for upvotes. |
| Jan 5–8 | Upload/finish demo video; set YouTube visibility to public or embeddable unlisted; verify the link plays. Add it to Product Hunt. | Allow ~12 hours after upload for YouTube processing; test by Jan 11. |
| Jan 6–8 | Send **individual** notes to genuine contacts/testers who actually care about writing tools or RTL software. Tell them the date and ask them to try Eddora and share honest thoughts if they wish. Never ask for upvotes. | Personal one-to-one messages only; no mass BCC, no copy-paste to strangers. |
| Jan 7–8 | Verify the Product Hunt page on desktop and mobile: images not cropped, video loads, links correct, name/tagline/description/tags right, maker comment reads naturally. | Screenshot the final page for the archive. |
| Jan 9–10 | Prepare launch-day workspace: open the metrics sheet, download links, reply bank, screenshots for X, calendar blocks for monitoring. Confirm comment-coverage shifts (who covers 00:00–06:00, 06:00–12:00, 12:00–18:00, 18:00–24:00 PT). | A simple shared doc is enough. |
| **Mon Jan 11**, ~9:00 AM PT | Post **X announcement** (“Tomorrow”, Post 2). | Website link only unless the scheduled PH page has been made Public. Confirm signups/downloads work. |
| **Mon Jan 11 evening** | Final checklist review and early sleep if covering go-live; no scope changes, no new features. | Use [`checklist.md`](checklist.md). |

**Optional:** If you want to share the scheduled Product Hunt link before launch, open the scheduled page, select the lock icon and choose **Public** (Product Hunt Help Center). If you are unsure, keep it private and share the website instead.

---

### Launch day — Tuesday, Jan 12, 2027

Product Hunt goes live at **12:01 AM PT**. It runs all day until midnight PT. Full checklist in [`checklist.md`](checklist.md); summary:

| PT window | What to do |
| :--- | :--- |
| 00:00–00:30 | Confirm launch is live; open the page; check all images/video/links; post the pinned maker comment if not automatic (it posts with launch); share launch link on X from maker + studio quote post. |
| 00:30–02:00 | Reply to every early comment; thank people; ask one specific follow-up; check downloads work from the page. |
| 02:00–06:00 | Check in at least once (Europe morning/Tehran midday). Reply to new comments. Do not spam refresh. |
| 06:00–09:00 | US morning begins. Post the launch-day X post (or move it to 06:00 PT), share in 1–2 communities **only if you are an active member and rules allow**; reply to comments within minutes where possible. |
| 09:00–14:00 | Peak US window. Stay present; answer questions; thank sharers; post the RTL follow-up around 11:00–14:00 PT if the conversation is active. Log feedback in the sheet and GitHub. |
| 14:00–17:00 | Reply to backlog; check GitHub downloads/stars/issue reports; fix nothing risky; gather questions for FAQ updates. |
| 17:00–23:59 | Cover US evening / next-morning Tehran. Reply to comments; avoid vote asks; at day end thank people and log final PH numbers (points/comments/rank if shown). |
| Before sleep | Send a short private thank-you to people who gave substantive feedback (no mass message). Note any urgent bug. |

**Launch-day content rules:** no “please upvote”, no giveaways tied to votes, no bought engagement, no company-account posting, no arguing with criticism. Ask people to try it and tell you what they think.

---

### First week after launch (Jan 13–19)

| Date | Action |
| :--- | :--- |
| **Wed Jan 13** | Post **Show HN** (see [`../social/other-channels.md`](../social/other-channels.md)) around 6:00–9:00 AM PT and be present for comments. Publish the **RTL follow-up on X** with a 15-second clip or card 04. Reply to Product Hunt comments. |
| Jan 13–14 | Submit to **Peerlist Launchpad**, **Uneed** and **MicroLaunch** (spread across two days; adapt copy). Use the same logo/gallery assets. Never ask for upvotes. |
| **Thu Jan 14 or Fri Jan 15** | Post the **thank-you + feedback request on X**. Publish a short GitHub Discussions thank-you/update if you have meaningful feedback to share. |
| Jan 15 | **48–72h metrics checkpoint:** release downloads by OS, GitHub stars/forks/issues, X link clicks/replies, PH comments/points, feedback themes. Update the tracking sheet. |
| Jan 16–19 | Triage feedback: label GitHub issues, reply to every thread, ship only well-tested critical fixes. Create **AlternativeTo** listing. Start a public “what we heard” list in Discussions if you have enough feedback. |

**Converting attention into actual users**

1. **One-click path:** the Product Hunt product link goes to the website where the hero CTA and download grid are visible; verify the top-of-page “Download Eddora” button works on mobile and desktop and that release buttons resolve to v1.6.0 assets.
2. **Reduce install friction:** reply to every “how do I install?” comment with the exact asset for their OS and the Flatpak command for Linux; warn about Windows SmartScreen/macOS Gatekeeper before they hit it, not after.
3. **Ask for the next action, not a vote:** “If you try it, tell me what you write in Markdown and what felt awkward.” Specific questions produce useful feedback and keep threads alive.
4. **Close the loop:** when a piece of feedback changes something or becomes an issue, reply and say what you did. Publicly visible follow-through turns a launch-day visitor into a user and advocate.
5. **No in-app telemetry:** keep the promise. Measure downloads, referrals, GitHub activity, comments and opt-in feedback only. Do not add tracking pixels or analytics to the app.

---

### Follow-up (Jan 20 – Feb 12+)

| Timing | Action |
| :--- | :--- |
| Jan 20–24 | Publish a short **launch retrospective** (X thread or Mimora site note / GitHub Discussion): what shipped, what you heard, top 3 themes, what’s next. Thank the community without exaggerating numbers. |
| Jan 20–31 | Ship a small, tested follow-up release (for example v1.5.1) if feedback produced safe fixes or small improvements. Announce it in GitHub Discussions and on X; update PH Product Page if appropriate. |
| Jan 25–Feb 5 | Submit to 1–2 relevant directories/communities that were intentionally skipped during launch week (e.g., AlternativeTo if not done, SaaSHub, one awesome-list PR only if criteria are met). Do not batch-spam. |
| Feb 1–12 | Review metrics vs goals; decide whether to invest in a 2-month relaunch with a **major** update. Product Hunt requires a relaunch request if the last launch was less than two months ago; do not plan a relaunch without a meaningful new version. |
| Ongoing | Keep GitHub Discussions responsive; collect opt-in testimonials with permission; maintain the release changelog; consider code signing and distribution channels (Winget/Homebrew/Flathub) as separate projects. |

---

## 3. Principles for a healthy launch

- **Be present, not promotional.** Product Hunt’s guide is explicit: answer every comment, split the day with your team, reply like a human. A launch with 30 thoughtful conversations is more valuable than a rank with empty comments.
- **Rank is not the only win.** Product of the Day is not guaranteed and not the only goal. The goals here are first international users, real feedback, downloads and visibility for Eddora and Mimora.
- **Do not game anything.** No paid votes, no vote rings, no fake accounts, no contests tied to upvotes, no mass DMs. It is against Product Hunt’s rules and can get the launch removed.
- **Stay in scope.** This package is marketing material only; any product, website or licence change follows the normal development and approval workflow.
