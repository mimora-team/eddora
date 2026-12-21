# Launch strategy and timeline

**Prepared:** 2026-12-20 (updated for GPL-3.0-or-later release plan)
**Recommended launch:** **Tuesday, 2027-01-26**, live at **12:01 AM Pacific Time** on Product Hunt
**Fallback date:** Tuesday, 2027-02-02 (only if launch gates slip)
**Platform baseline:** Eddora **v1.7.0**, the GPL-3.0-or-later release targeted for **Tuesday, 2027-01-05**. The previous v1.6.0 release (2026-12-20) predates the licence change and must not be described as open source.

This schedule was shifted by two weeks after the GPL-3.0-or-later licence and `TRADEMARK.md` brand policy were added. It reserves a clean release window on 5 January for **v1.7.0**, a buffer for verifying the GPL metadata and downloads, and still avoids launching during the December holidays or New Year week.

---

## 1. Recommended date and why

Product Hunt’s current guidance (Launch Guide, updated November 2026):

- A launch goes live at **12:01 AM Pacific Time** on the scheduled date and runs for that full day until midnight PT.
- You can schedule from **tomorrow up to 30 days ahead**; each person can hunt up to 2 launches per day.
- “There’s no magic weekday that guarantees a top spot.” Weekdays usually bring more traffic and more competition; weekends are quieter on both fronts. Pick a day you are fully prepared and present.
- Launching is free; a personal account with a verified email is required; company/brand accounts cannot post. Featuring is an editorial decision, not a checklist.

**Recommendation:** **Tuesday, January 26, 2027**. The two-week shift from the original 12 January target gives time to publish and validate **Eddora v1.7.0** under GPL-3.0-or-later on 5 January, verify GitHub licence detection, the website, About dialog and installer/AppStream metadata, produce the demo video, and prepare the Product Hunt page using the now-accurate open-source copy. It remains a normal high-attention weekday, clear of the New Year holiday week. If the GPL-licensed release is not live and verified by 11 January, move to **Tuesday, 2 February 2027**.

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

### Phase 0 — Approve licence work and prepare the v1.7.0 release (Dec 20–22; holiday pause Dec 23–Jan 3)

| Date | Action | Owner | Output |
| :--- | :--- | :--- | :--- |
| **Sun Dec 20** | Read this package; confirm launch **Jan 26** (fallback **Feb 2**); review the GPL-3.0-or-later branch (`LICENSE`, `TRADEMARK.md`, README, site, About dialog, installer/AppStream metadata, release workflow and launch copy). | Mimora/Maker | Decision recorded. No public open-source announcement while v1.6.0 is still the latest download. |
| **Mon Dec 21** | Review this rescheduled package; make any tone or positioning edits. | Maker | Copy and assets signed off. |
| **Tue Dec 22** | Approve the GPL licence branch for merge. If changes are requested, finish them before the holiday pause. | Mimora | Licence branch ready to merge. |
| **Dec 23 – Jan 3** | Holiday-light window: optional recording of the demo video, drafting the Product Hunt page using [`../submission/product-hunt.md`](../submission/product-hunt.md), creating/refreshing the maker’s personal Product Hunt account with verified email, and reading community rules. Do not announce a launch date or open-source licence yet. | Maker | Draft page, video footage and account ready. |
| **Mon Jan 4** | **Go/no-go #1:** confirm the licence branch is approved for merge and the v1.7.0 release plan is ready. If not, keep the Jan 26 target only if the release can still go out 5 January; otherwise move the launch to **Feb 2**. | Mimora/Maker | Release approved for 5 January. |

**Go/no-go rule:** the GPL-licensed release **v1.7.0** must be published on **5 January** (or before scheduling) and verified. If it is not live by **11 January**, move the launch to **2 February** and keep working. Never publish contradictory licence claims or describe v1.6.0 binaries as GPL-licensed.

---

### Phase 1 — Release v1.7.0 and prepare the launch (Jan 5–11)

| Date | Action | Notes |
| :--- | :--- | :--- |
| **Tue Jan 5** | **Publish Eddora v1.7.0 under GPL-3.0-or-later.** Merge the approved licence branch, bump version/CHANGELOG/site/AppStream metadata, tag `v1.7.0`, push `dev`, `main` and tags, and monitor the Release and landing-page workflows to success. Refresh version-bearing About/menu captures from the v1.7.0 build. | Holiday-light release day. Do not schedule the Product Hunt page until the release workflow succeeds. |
| Jan 5–7 | **Verify the GPL release surface.** Confirm GitHub licence detection, README/LICENSE/TRADEMARK links, About dialog notice, Windows installer copyright, AppStream `GPL-3.0-or-later`, release notes, website hero/footer/licence link, `/releases/latest` resolves to v1.7.0 and all three platform families have assets and checksums. Smoke-test v1.7.0 downloads on clean Windows, macOS and Linux environments. | Any blocker goes through the normal dev-qa-release workflow; keep the fallback Feb 2 date handy. |
| Jan 8–11 | **Finish launch media.** Record/finalise the 48-second demo video, upload it to YouTube (public or embeddable unlisted) by **15 January**, and allow ~12 hours for processing. Update the Product Hunt draft with v1.7.0 asset links, GPL-3.0-or-later open-source copy, gallery images 01–07, logo (`thumbnail-240.png`) and maker comment from [`../submission/maker-comment.md`](../submission/maker-comment.md). | Save as draft until required fields are complete and QA’d. |
| **Mon Jan 11** | **Go/no-go #2:** confirm v1.7.0 is live and carries GPL-3.0-or-later, video is on track by Jan 15, and the Product Hunt draft is complete. If all green, keep Jan 26; otherwise switch to **Feb 2**. | Do not schedule while any gate is open. |

**Community warm-up (daily, 15–20 minutes from now until launch):** follow Product Hunt’s advice to “get involved early.” Upvote launches you genuinely like, leave specific useful comments, browse Forums. Do not mention Eddora unless directly relevant and allowed; never drop links on other launches. This builds a real profile and familiarity with the community’s norms.

---

### Phase 2 — Pre-launch (Jan 12–25)

| Date | Action | Detail |
| :--- | :--- | :--- |
| **Tue Jan 12** | **Schedule the launch in Product Hunt for Tue Jan 26** (within the 30-day window; all required fields complete). Re-open and verify the scheduled page. | Scheduling early lets Product Hunt review the page and gives you the pre-launch dashboard/link. You can still edit or change the date. Do not link or announce the scheduled page publicly yet. |
| Jan 12–15 | Upload the demo video (YouTube by **Jan 15**); set visibility to public or embeddable unlisted; verify playback by Jan 22 and add the URL to the Product Hunt page. | Allow ~12 hours after upload for YouTube processing. |
| Jan 13–15 | Send **individual** notes to genuine contacts/testers who actually care about writing tools or RTL software. Tell them the date and invite them to try Eddora and share honest feedback if they wish. Never ask for upvotes. | Personal one-to-one messages only; no mass BCC, no copy-paste to strangers. You may now say Eddora v1.7.0 is open source under GPL-3.0-or-later. |
| Jan 13–16 | Read the live rules for any subreddit you plan to use; decide whether to ask moderators first. Drop any community that does not welcome maker posts. Confirm the final Product Hunt page on desktop and mobile. | Rules were not machine-verifiable during prep; verify in a browser. |
| **Tue Jan 19, ~9:00 AM PT** | Post **X teaser #1** (see [`../social/x-campaign.md`](../social/x-campaign.md), Post 1). | Link to website; do not ask for upvotes. |
| Jan 20–22 | Final page/video QA; verify the demo video plays publicly by Jan 22; prepare launch-day workspace, metrics sheet, reply bank, screenshots for X and comment-coverage shifts. | Confirm coverage for 00:00–06:00, 06:00–12:00, 12:00–18:00, 18:00–24:00 PT. |
| Jan 23–24 | Rest / light final checks. No new features, no risky site edits. | Capture the baseline metrics row on **Jan 25 evening**. |
| **Mon Jan 25, ~9:00 AM PT** | Post **X announcement** (“Tomorrow”, Post 2). Confirm the scheduled Product Hunt launch is still set for Jan 26; dry-run install/comment links from a non-logged-in browser and a phone. | Website link only unless the scheduled PH page has been made Public. Final checklist review. |

**Optional:** If you want to share the scheduled Product Hunt link before launch, open the scheduled page, select the lock icon and choose **Public** (Product Hunt Help Center). If you are unsure, keep it private and share the website instead.

---

### Launch day — Tuesday, Jan 26, 2027

Product Hunt goes live at **12:01 AM PT**. It runs all day until midnight PT. Full checklist in [`checklist.md`](checklist.md); summary:

| PT window | What to do |
| :--- | :--- |
| 00:00–00:30 | Confirm launch is live; open the page; check all images/video/links; post the pinned maker comment if not automatic (it posts with launch); share launch link on X from maker + studio quote post. |
| 00:30–02:00 | Reply to every early comment; thank people; ask one specific follow-up; check downloads work from the page and v1.7.0/GPL metadata is visible. |
| 02:00–06:00 | Check in at least once (Europe morning/Tehran midday). Reply to new comments. Do not spam refresh. |
| 06:00–09:00 | US morning begins. Post the launch-day X post (or move it to 06:00 PT), share in 1–2 communities **only if you are an active member and rules allow**; reply to comments within minutes where possible. |
| 09:00–14:00 | Peak US window. Stay present; answer questions; thank sharers; post the RTL follow-up around 11:00–14:00 PT if the conversation is active. Log feedback in the sheet and GitHub. |
| 14:00–17:00 | Reply to backlog; check GitHub downloads/stars/issue reports; fix nothing risky; gather questions for FAQ updates. |
| 17:00–23:59 | Cover US evening / next-morning Tehran. Reply to comments; avoid vote asks; at day end thank people and log final PH numbers (points/comments/rank if shown). |
| Before sleep | Send a short private thank-you to people who gave substantive feedback (no mass message). Note any urgent bug. |

**Launch-day content rules:** no “please upvote”, no giveaways tied to votes, no bought engagement, no company-account posting, no arguing with criticism. Ask people to try it and tell you what they think.

---

### First week after launch (Jan 27 – Feb 2)

| Date | Action |
| :--- | :--- |
| **Wed Jan 27** | Post **Show HN** (see [`../social/other-channels.md`](../social/other-channels.md)) around 6:00–9:00 AM PT and be present for comments. Publish the **RTL follow-up on X** with a 15-second clip or card 04. Reply to Product Hunt comments. |
| Jan 27–29 | Submit to **Peerlist Launchpad**, **Uneed** and **MicroLaunch** (spread across these days; adapt copy). Use the same logo/gallery assets. Never ask for upvotes. |
| **Thu Jan 28 or Fri Jan 29** | Post the **thank-you + feedback request on X**. Publish a short GitHub Discussions thank-you/update if you have meaningful feedback to share. |
| Jan 29 | **48–72h metrics checkpoint:** release downloads by OS, GitHub stars/forks/issues, X link clicks/replies, PH comments/points, feedback themes. Update the tracking sheet. |
| Jan 30 – Feb 2 | Triage feedback: label GitHub issues, reply to every thread, ship only well-tested critical fixes. Create the **AlternativeTo** listing (GPL-3.0-or-later; brand assets under TRADEMARK.md). Start a public “what we heard” list in Discussions if you have enough feedback. |
| **Tue Feb 2** | **7-day scorecard vs goals.** |

**Converting attention into actual users**

1. **One-click path:** the Product Hunt product link goes to the website where the hero CTA and download grid are visible; verify the top-of-page “Download Eddora” button works on mobile and desktop and that release buttons resolve to v1.7.0 assets.
2. **Reduce install friction:** reply to every “how do I install?” comment with the exact asset for their OS and the Flatpak command for Linux; warn about Windows SmartScreen/macOS Gatekeeper before they hit it, not after.
3. **Ask for the next action, not a vote:** “If you try it, tell me what you write in Markdown and what felt awkward.” Specific questions produce useful feedback and keep threads alive.
4. **Close the loop:** when a piece of feedback changes something or becomes an issue, reply and say what you did. Publicly visible follow-through turns a launch-day visitor into a user and advocate.
5. **No in-app telemetry:** keep the promise. Measure downloads, referrals, GitHub activity, comments and opt-in feedback only. Do not add tracking pixels or analytics to the app.

---

### Follow-up (Feb 3 – Feb 25+)

| Timing | Action |
| :--- | :--- |
| Feb 3–8 | Publish a short **launch retrospective** (X thread or Mimora site note / GitHub Discussion): what shipped, what you heard, top 3 themes, what’s next. Thank the community without exaggerating numbers. |
| Feb 3–15 | Ship a small, tested follow-up release (for example v1.7.1) if feedback produced safe fixes or small improvements. Announce it in GitHub Discussions and on X; update PH Product Page if appropriate. |
| Feb 8–19 | Submit to 1–2 relevant directories/communities that were intentionally skipped during launch week (e.g., AlternativeTo if not done, SaaSHub, one awesome-list PR only if criteria are met). Do not batch-spam. |
| Feb 15–25 | Review metrics vs goals; decide whether to invest in a 2-month relaunch with a **major** update. Product Hunt requires a relaunch request if the last launch was less than two months ago; do not plan a relaunch without a meaningful new version. |
| **Feb 25** | **30-day review.** |
| Ongoing | Keep GitHub Discussions responsive; collect opt-in testimonials with permission; maintain the release changelog; consider code signing and distribution channels (Winget/Homebrew/Flathub) as separate projects. |

---

## 3. Principles for a healthy launch

- **Be present, not promotional.** Product Hunt’s guide is explicit: answer every comment, split the day with your team, reply like a human. A launch with 30 thoughtful conversations is more valuable than a rank with empty comments.
- **Rank is not the only win.** Product of the Day is not guaranteed and not the only goal. The goals here are first international users, real feedback, downloads and visibility for Eddora and Mimora.
- **Do not game anything.** No paid votes, no vote rings, no fake accounts, no contests tied to upvotes, no mass DMs. It is against Product Hunt’s rules and can get the launch removed.
- **Keep licence messaging accurate.** From 5 January, v1.7.0 is GPL-3.0-or-later for the application code; the Eddora name, logo and visual identity remain Mimora Team brand assets under `TRADEMARK.md`. Never describe older v1.6.0 binaries as GPL-licensed.
- **Stay in scope.** Any product, website or licence change follows the normal development and approval workflow.
