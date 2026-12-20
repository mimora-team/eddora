# Success metrics and measurement plan

**Prepared:** 2026-12-20 · **Launch:** 2027-01-26 · **Baseline:** v1.7.0 release day

The point of this launch is **first international users, honest feedback and visibility for Eddora (and Mimora as its maker)** — not a vanity badge. Rank and upvotes are inputs we watch, not the definition of success.

> **Measurement constraint:** Eddora deliberately ships no telemetry, and the website has no analytics today. We will not invent user numbers and will not add hidden tracking to the app. This plan measures what is observable (Product Hunt, GitHub, X, opt-in feedback) and labels every estimate honestly.

---

## 1. Baseline snapshot (2026-12-20 ~12:00 UTC)

| Metric | Baseline | Source / note |
| :--- | ---: | :--- |
| GitHub stars / forks / watchers / open issues | 0 / 0 / 0 / 0 | GitHub API |
| v1.7.0 app-asset downloads | Record after the GPL-licensed v1.7.0 release publishes on 2027-01-05 (the pre-GPL v1.6.0 release is not a launch baseline) | GitHub release API; cumulative downloads, not unique users |
| GitHub repository views / clones | Owner must read Insights → Traffic; not public before launch | Record manually on Jan 25 as Day 0 |
| Website sessions / referrals | Not measurable yet | No analytics in `site/`; do not guess |
| Product Hunt page | Not created / not verified | Create before launch; baseline 0 |
| X followers / impressions | Check @MimoraDev and @r_amajd analytics | Record manually on Jan 25 |
| Opt-in feedback / confirmed users | 0 tracked | Manual feedback log |
| Contributors / issues from outsiders | 0 | GitHub API |

**Baseline rule:** update this table on **Jan 25** (Day 0) before the launch goes live, and keep raw snapshots with timestamps. GitHub download counts are cumulative; compute daily deltas from the previous snapshot.

---

## 2. Goals: commit / good / stretch

Targets are planning hypotheses for a brand-new product with near-zero baseline and no existing email list. Revisit them at the 48-hour check-in; do not treat them as guarantees. The **Commit** column is what “the launch worked” means. Numbers are cumulative for the first **7 days** unless noted.

| Metric | Commit (minimum success) | Good | Stretch | How measured |
| :--- | :--- | :--- | :--- | :--- |
| **App downloads** (all OS assets, 7 days) | **≥ 100** | ≥ 350 | ≥ 1,000 | Sum of GitHub release asset `download_count` deltas for the 5 app assets (exclude SHA256SUMS) between Day 0 and Day 7 |
| **Platform breadth** | Downloads on ≥ 2 OS families | ≥ 3 OS families | ≥ 3 OS families with meaningful counts | Per-asset deltas grouped Windows / macOS / Linux |
| **30-day downloads** | ≥ 250 | ≥ 800 | ≥ 2,000 | Same method at Day 30 |
| **Product Hunt engagement** | ≥ 15 substantive comments/replies; 100% of comments answered on launch day | ≥ 30 substantive comments; ≥ 100 points | Top-5 featured finish / Product of the Day shortlist | Product Hunt dashboard (points, comments, rank/position). Upvotes are recorded but not a standalone goal. |
| **Product Hunt → website** | ≥ 150 website sessions from `utm_source=producthunt` **if analytics exists**; otherwise marked “not measurable” | ≥ 600 sessions | ≥ 2,000 sessions | Privacy-friendly website analytics after a separate approved change; or UTM clicks from links you control |
| **GitHub repository views** (14-day Insights window) | ≥ 300 views | ≥ 1,000 views | ≥ 3,000 views | GitHub Insights → Traffic (owner account); note GitHub’s 14-day rolling window |
| **GitHub stars** | **≥ 25** | ≥ 75 | ≥ 200 | GitHub API / repo page; baseline 0 |
| **GitHub issues / Discussions from non-makers** | ≥ 5 threads | ≥ 15 threads | ≥ 40 threads | Repo + Discussions; count only real, non-duplicate, non-test posts |
| **X link clicks** (week of launch) | ≥ 50 | ≥ 200 | ≥ 800 | X Analytics native |
| **X meaningful replies / quote posts** | ≥ 10 | ≥ 30 | ≥ 80 | Manual count: questions, feedback or genuine shares — not generic “congrats” or bots |
| **Substantive feedback items** (PH + Reddit + HN + GitHub + email) | **≥ 15** | ≥ 40 | ≥ 100 | Feedback log; “substantive” = says what they tried, what worked, what broke or what they need |
| **Actionable product ideas / bugs** | **≥ 5** | ≥ 15 | ≥ 30 | Triage into GitHub issues/Discussions; mark “actionable” only if reproducible or a clear product need |
| **Confirmed users (self-reported)** | **≥ 10** people say they installed/tried it | ≥ 30 | ≥ 100 | Opt-in comments/replies/Discussions/emails. Lower bound only; never extrapolate as active users |
| **Opt-in testimonials / permission to quote** | ≥ 1 | ≥ 3 | ≥ 10 | Explicit permission recorded; no editing beyond light typo fixes |
| **Critical bugs reported** | Triage all; fix or document workaround for launch blockers | Same | Same | GitHub issues; quality matters more than “zero bugs” |

**Primary success definition:** Commit-level downloads × platform breadth + ≥ 15 substantive feedback items + ≥ 5 actionable improvements + ≥ 10 self-reported users. Product Hunt rank is a bonus, not a pass/fail criterion. Even a non-featured launch that hits these is a success.

---

## 3. Vanity vs meaningful metrics

| Vanity / easy to misread | Why it misleads | Meaningful signal to watch instead |
| :--- | :--- | :--- |
| Upvotes / points alone | Product Hunt’s own guidance says points depend on featured status, authenticity and other signals; upvotes don’t equal users. | Substantive comments, click-through to the product, downloads, opt-in feedback. |
| “#1” or launch badge without context | Awards are nice but can mask zero adoption; a launch can “win the day” and still have no users. | Downloads by platform, returning conversations, issue reports, self-reported use. |
| Impressions / follower count | Reach is not attention or adoption. | X link clicks, reply quality, GitHub referrals, direct downloads. |
| Total downloads without source/platform | One download can be a re-download, a mirror/bot, or an OS mismatch; download counts are cumulative and not unique users. | Per-OS download deltas, correlation with launch-day referral traffic, and people saying what they installed. |
| GitHub stars | Easy to accumulate without use (friends, bookmarking). | Quality of issues/Discussions, contributors, downloads, users describing workflows. |
| Calling the pre-GPL v1.6.0 build “open source” | v1.6.0 binaries predate the GPL-3.0-or-later licence; an inaccurate licence claim damages trust. | Publish v1.7.0 on 5 January 2027, then state GPL-3.0-or-later for code and the separate brand policy clearly. |
| Raw comment count filled with “Congrats!” | Generic comments don’t help the product. | Count only substantive comments (specific feature, bug or workflow). |
| Page views without conversion | Traffic that bounces is noise. | Downloads per session (if analytics exists), click-through from PH launch page to site, feedback rate. |

**Key rule:** report **leading indicators** (comments/replies, clicks, repository views) alongside **outcome indicators** (downloads, confirmed users, actionable feedback). Never substitute one for the other.

---

## 4. Data sources and collection routine

| Source | What it gives | Access / caveats | Routine |
| :--- | :--- | :--- | :--- |
| Product Hunt launch dashboard | Position/rank, points, comments, perhaps page activity | Maker account; exact traffic may not be exposed; leaderboard is dynamic | Screenshot/record at 09:00, 12:00, 18:00 PT and end of day; log comments manually |
| Website (currently none) | Sessions, referrers, UTM campaigns | No analytics today; adding privacy-friendly analytics is a separate approved change to `site/` | If added before launch, create a launch dashboard filtered by `utm_campaign=eddora_ph_2027_01` |
| GitHub release API | Cumulative `download_count` per asset | Public; includes automated downloads/mirrors; no unique-user data | Snapshot at Day 0, 1, 3, 7, 14, 30; compute deltas and per-OS totals |
| GitHub repo Insights → Traffic | Views, unique visitors, clones, top referrers (owner only) | 14-day rolling window; clones include CI/automation; export/paste into sheet daily | Record views, top referrers, and landing pages daily through Day 14 |
| GitHub stars/forks/watchers/issues/Discussions | Community interest and feedback | Public API; check for test/duplicate issues | Snapshot at same times as downloads |
| X Analytics | Impressions, engagements, link clicks, profile visits | Native analytics; small numbers fluctuate | Snapshot per post 24h and 7 days after posting |
| Manual feedback log | Quotes, OS, source, theme, sentiment, follow-up | Time-consuming but the most valuable data | Add during launch day, dedupe daily; link to public comment/issue when possible |
| GitHub Discussions / Issues / email | Bugs, feature requests, questions | Security issues go through private advisories only | Triage daily; label; count actionable vs noise |

**Suggested feedback-log columns:** date · source (PH/X/Reddit/HN/Discussion/issue/email) · community/person (public handle only) · OS · what they tried · what worked · what broke / request · theme tag · actionable? (Y/N + issue link) · permission to quote? · follow-up sent?

---

## 5. How we can claim “actual new users” honestly

Because there is no telemetry, **installed-and-active users cannot be directly measured**. We will not pretend GitHub downloads equal users. Report three transparent layers:

1. **Download intent:** total app-asset downloads and per-OS deltas (GitHub API). Label as downloads, not users.
2. **Self-reported tried users:** count of distinct people who explicitly say they installed/tried Eddora in a public comment, Discussion, reply or email, with permission to count them anonymously. This is a lower bound, not a total.
3. **Opt-in qualitative proof:** feedback themes, testimonials with permission, issues filed, and follow-up conversations that show real use (“I exported a PDF”, “I wrote an Arabic essay”, etc.).

Optionally ask a single opt-in question in the GitHub welcome/launch Discussion: “If you tried Eddora, which OS, and what did you write?” Do not require an account to download; do not add an in-app survey/telemetry pop-up. If a simple external feedback form is used, it must be clearly optional and separate from the app.

**What we will not claim:** "we have X active users," "thousands of writers," "open-source community" before the GPL-licensed v1.7.0 release ships on 5 January 2027, or any number not directly observed. After that release, open source under GPL-3.0-or-later is a factual claim we can make — while keeping the brand-asset carve-out clear. If a testimonial mentions a specific use, ask permission before quoting.

---

## 6. Check-in cadence and reporting template

| When | What to capture | Decision |
| :--- | :--- | :--- |
| **Day 0 — Jan 25 evening** | Baseline row: downloads, stars, followers, repo insights (if available), feedback log empty | Confirm targets and tracking sheet |
| **Hour 1–4 (launch day)** | PH live? comments answered? X clicks, early downloads, critical bugs | Fix blockers; keep replying; no panic changes |
| **24 hours (Jan 27)** | Downloads Day 1 delta by OS, PH points/comments/rank, X clicks/replies, GitHub views/stars/issues, feedback count/themes | Adjust messaging/FAQ; decide thank-you and HN timing |
| **72 hours (Jan 29)** | 3-day deltas, feedback themes, issues, directories status | Triage top feedback; plan follow-up release only if justified |
| **7 days (Feb 2)** | All Commit/Good/Stretch goals: downloads, platform breadth, stars, substantive feedback, actionable ideas, confirmed users, X, repo views | Write first-week scorecard vs goals |
| **30 days (Feb 25)** | Cumulative downloads, 30-day download goal, stars/forks, issues solved, testimonials, directory results | Decide follow-up work; plan retrospective; consider future relaunch only with major update |

**Launch scorecard template**

| Metric | Baseline (Jan 25) | Day 1 | Day 7 | Day 30 | Goal (Commit) | Status | Notes |
| :--- | ---: | ---: | ---: | ---: | ---: | :--- | :--- |
| App downloads (all OS) | Record after v1.7.0 release *(v1.5.0 prior: 6)* | | | | 100 (7d) | | |
| — Windows x64 | 1 | | | | — | | |
| — macOS arm64 + x64 | 2 | | | | — | | |
| — Linux Flatpak + AppImage | 3 | | | | — | | |
| GitHub stars | 0 | | | | 25 | | |
| GitHub views (Insights) | — | | | | 300 | | |
| GitHub issues/Discussions (non-maker) | 0 | | | | 5 | | |
| PH points / comments / rank | 0 / 0 / — | | | | 15+ substantive comments | | |
| Website sessions from PH (if measurable) | — | | | | 150 | | |
| X link clicks / meaningful replies | — | | | | 50 / 10 | | |
| Substantive feedback items | 0 | | | | 15 | | |
| Actionable ideas/bugs | 0 | | | | 5 | | |
| Self-reported tried users | 0 | | | | 10 | | |

---

## 7. Guardrails

- **No vote buying, vote trading, bots, fake accounts, fake reviews or incentivised votes.** Product Hunt can remove launches and ban accounts; it also makes the metrics meaningless.
- **No fabricated numbers** — not in posts, not in testimonials, not in the launch retrospective. If something was not measured, write “not measured”.
- **No app telemetry** and no hidden tracking; respect the product’s “no telemetry” promise. Any website analytics must be a separate, approved change to `site/`, disclosed in the website’s privacy information if required.
- **Download counts are not unique users.** Always label them as downloads and show the caveat.
- **No misleading attribution:** check whether “downloads” came from launch-day referrals or prior baseline/mirrors.
- **Protect private information:** never publish email addresses, IPs or private feedback without permission; use public handles only with consent.
