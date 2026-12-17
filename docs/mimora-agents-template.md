# AGENTS.md — Mimora Team app contributor and agent guide

This is the shared contributor and agent guide for Mimora Team applications.
Copy it to the root of an application repository as `AGENTS.md` and fill in the
**Project-specific rules** section at the end. Read the whole file before
touching branches, code, branding, docs, packaging or releases.

Two kinds of rules live here:

- **Mandatory rules** cover ownership, official Mimora assets, Git and release
  integrity, security and user-data safety. They apply in full to every app.
- **Strong defaults** cover the Nordic design language, themes, RTL,
  typography, verification, documentation and delivery conventions. Adapt or
  omit a default only for a clear product reason, and record the reason in the
  project-specific section.

## Ownership, naming and legal

- Every product is a **Mimora Team** product (https://mimora.dev). Keep the
  current copyright line, for example `© 2026 Mimora Team`, in `LICENSE`, the
  README, the product's about/credits surface, package metadata, installers,
  stores and the landing-page footer.
- Use the product name and tagline approved for that app exactly. Never ship an
  internal codename, a legacy name or another Mimora product's tagline.
- Standard coordinates for a new app with slug `<app>` are repository
  `mimora-team/<app>`, app ID `dev.mimora.<app>`, landing page
  `https://<app>.mimora.dev`, and asset names based on the lowercase slug. Do
  not rename a shipped identity without an explicit task covering every
  surface and migration.
- Default to the product's existing proprietary Mimora license notice unless an
  approved product-specific license says otherwise. Never remove ownership
  notices or third-party attributions from shipped files or installers.
- The official **Mimora wordmark and emblem** come only from
  https://github.com/mimora-team/website. Use the supplied derivatives
  unmodified: never redraw, trace, stretch, recolor, crop or substitute them.
  Product icons are separate approved brand assets, not redrawn Mimora marks.
- Keep third-party license files beside the assets they cover (for example
  font license files) and repeat the attributions in the product's legal/about
  surfaces. Do not add a dependency or asset without confirming a compatible
  license and recording its source and notice.
- Never hand-edit binary icon exports. Regenerate PNG, ICO, ICNS, WebP or store
  icons from the approved vector masters and keep those masters in the repo.
- All fonts, icons and brand assets needed by the core UI must be bundled or
  compiled into the app so it does not depend on third-party CDNs or
  system-installed brand fonts.

## Nordic design defaults

The Mimora Nordic style is calm clarity: quiet surfaces, generous spacing, a
clear typographic hierarchy, restrained rune-gold accents and no visual noise.
Avoid neon, glassmorphism, heavy gradients, drop-shadow clutter, emoji as
chrome and purely decorative animation. These rules are strong defaults;
record product-driven adaptations in the project-specific section.

### Palette and tokens

Core brand constants:

- **Nordic Blue `#0B2D4B`** — primary ink, dark chrome and surfaces, and
  primary actions in the light theme.
- **Fjord Blue `#4A7CA6`** — secondary blue, links and cool highlights.
- **Ivory Cream `#F7F6F1`** — paper/content surfaces, light backgrounds and
  text on navy.
- **Stone Gray `#6B7280`** — muted text and borders.
- **Rune Gold `#D4AF37`** — restrained accent for rules, ornaments, focus
  details, active controls and dark-theme emphasis.

Define semantic product tokens (window, chrome, surface, border, text, accent,
link, selection, danger and so on) in one theme module rather than hardcoding
raw colors in components. Derive complete dark and light token sets from the
brand constants. Use darker gold variants where needed so text, icons and
focus indicators remain readable on ivory; avoid gold as large fills or body
copy. Meet WCAG AA contrast for text, meaningful icons and essential controls,
and never communicate state by color alone.

### Themes, typography and iconography

- Ship hand-tuned **dark and light themes** with a persisted preference, a
  sensible first-run default (follow the platform color scheme where
  available) and parity across every control and state.
- The **dark theme** is Nordic night: deep Nordic-blue window, chrome and
  editor surfaces, ivory text and restrained rune-gold accents. Where the
  product has a reading, writing or preview canvas, render it on an ivory-paper
  surface even in the dark theme.
- The **light theme** uses ivory-cream surfaces, Nordic-blue text and primary
  actions, fjord-blue secondary details and rune-gold accents.
- If the app displays code, keep code blocks dark Nordic navy in both themes
  with readable light syntax colors, a language label where useful and a
  one-click copy action.
- Typography defaults:
  - **Vazirmatn** for interface copy and RTL (Arabic/Persian) prose, including
    RTL headings.
  - **Cormorant Garamond** for the wordmark and display headings in English /
    LTR content.
  - **JetBrains Mono** for code, code blocks and technical labels.
  - Bundle font files with their license texts; never italicize or letterspace
    Arabic script as a styling effect.
- Use one licensed outline icon family consistently; **Lucide** (ISC) is the
  default choice, and its license file must be preserved. Never use emoji as a
  product logo or functional UI icon, avoid mixing unrelated icon families,
  and do not draw a substitute for an official Mimora mark.

### Interaction, motion and accessibility

- Every core action must be keyboard reachable, visibly labeled and usable with
  a visible focus state. Give icon-only controls accessible names.
- Keep motion short and purposeful, and respect the platform's reduced-motion
  setting where one exists.
- In desktop apps, keep native window/caption controls at the platform's
  expected physical position even when app content mirrors for RTL.

## RTL and language defaults

Apply these defaults wherever the product presents user-authored prose or ships
to RTL locales:

- Support automatic text direction and provide an explicit RTL/LTR override
  where ambiguous or mixed content would make the wrong choice. Mirror app
  chrome, navigation, toolbars, dialogs, lists, tables and content layout for
  RTL using logical layout properties; mirror directional icons as well.
- **Arabic is the reference RTL language** for bundled RTL samples, README
  examples, release screenshots and visual QA. Do not use Persian text or
  Persian-specific letters as generic RTL sample or screenshot filler.
- When the app ships sample content, keep at least one working Arabic RTL sample
  and one English LTR sample. Use Vazirmatn for Arabic prose with proper
  shaping; never use italics or letterspacing on Arabic.
- Keep literal technical content **left-to-right and left-aligned** even in an
  RTL interface: code spans, code blocks, commands, paths, URLs, e-mail
  addresses, package names and identifiers. Add direction marks or direction
  isolation where the text engine needs them, and use the bundled monospace
  font for code.
- Mirror app content, not operating-system conventions: title-bar caption
  buttons and other platform chrome follow the platform's physical position.

## Git workflow (mandatory)

### Branch model

- **`main` is release-only.**
  - Never develop, refactor, rename, format or "quickly fix" directly on
    `main`.
  - `main` advances only when a release is actually being prepared: merge the
    tested `dev` branch into `main` with `--no-ff`, then create an annotated
    release tag (`vX.Y.Z`).
  - Do not merge work branches directly into `main`.
- **`dev` is the integration and working branch.**
  - Every feature, fix and documentation task starts from up-to-date `dev` and
    is merged back into `dev`.
  - `dev` must build and pass its tests after every feature merge.
  - Leave the checkout on `dev` when a task is finished.
- **Work branches** use `feature/<short-kebab-name>`, `fix/<short-kebab-name>`
  or `docs/<short-kebab-name>` according to the concern.
  - One branch addresses one coherent feature, fix or concern.
  - **A work branch must contain several small, logical commits** — do not
    squash a feature into one giant commit. Split by concern (for example:
    assets, implementation, tests, docs).
  - Merge completed work branches into `dev` with **`--no-ff`** so the topology
    and individual commits remain visible in history.
  - Merged work branches may be kept locally for inspection; do not reuse them
    for new work.

### Day-to-day feature workflow

```bash
# 1. Start from the integration branch
git switch dev
git pull --ff-only            # when a remote is configured

# 2. Create the work branch
git switch -c feature/<name> dev

# 3. Make several focused commits (see commit rules below)
git add <paths>
git commit -m "feat(scope): ..."

# 4. Verify the branch (build, tests, UI screenshots if visual)

# 5. Integrate back into dev with a true merge commit
git switch dev
git merge --no-ff feature/<name> -m "Merge feature/<name> into dev"

# 6. Re-run verification on the merge result and push dev
```

### Release workflow

Only perform a release when the task says a release is prepared (or the user
asks for one). A release promotes the tested `dev` state, not an arbitrary work
branch:

```bash
# preconditions: dev is green, working tree clean, screenshots/docs current
git switch main
git merge --no-ff dev -m "chore(release): vX.Y.Z"
git tag -a vX.Y.Z -m "<Product> vX.Y.Z"
git switch dev
git push origin dev main --tags
```

- Create the annotated tag on the release merge commit on `main`.
- Never rewrite published history or force-push `main` or `dev`.
- If no remote is configured or it is unavailable, stop after creating local
  commits and report that nothing could be pushed.

## Commit conventions (mandatory)

- Use **Conventional Commits**: `feat(scope):`, `fix(scope):`, `docs(scope):`,
  `test(scope):`, `ci(scope):`, `build(scope):`, `chore(scope):`,
  `refactor(scope):`, `style(scope):`, `perf(scope):` and `revert(scope):`.
  The scope is optional for repo-wide changes.
- Write the subject in the imperative mood, lower-case after the prefix, with
  no trailing period, ideally 72 characters or fewer.
- Use the body to explain **why** and any behavior that is not obvious from the
  diff. Wrap body lines at 72 characters. Mark breaking changes with `!` in the
  prefix and a `BREAKING CHANGE:` footer.
- Keep each commit to one logical change. Do not mix a rename, a theme change,
  new screenshots and unrelated cleanup in the same commit.
- Stage explicit paths (`git add <paths>`) rather than blindly staging
  everything. Never commit `build/`, build or package outputs, IDE files, logs,
  local test artifacts, secrets or local/debug screenshots.
- Commit documentation and curated screenshots with the feature they describe,
  or in a dedicated docs branch when they are a cross-cutting refresh.
- Rewriting `main` or `dev` history is forbidden. Do not amend or force-push
  commits that have already been pushed.

## Versioning, releases and distribution (mandatory where applicable)

- Use Semantic Versioning tags `vMAJOR.MINOR.PATCH`. A release promotes tested
  `dev` to `main`, never an arbitrary work branch and never a direct commit on
  `main`.
- Require a green build and tests, a clean worktree, current docs/screenshots
  and complete release metadata before tagging. Annotated tags are created on
  the release merge commit on `main` and are never moved or rewritten.
- Maintain one source of truth for the version and synchronize every surface
  during release preparation: build/project manifest, runtime/about version,
  platform resource or package metadata, installer defaults, store/AppStream
  metadata and any docs that show the release version. Release automation must
  build from the tagged commit and fail on version mismatch.
- Name release artifacts consistently as
  `<Product>-<version>-<platform>-<arch>` with the platform's required
  extension, publish checksums (default `SHA256SUMS.txt`), and make
  landing-page download suffixes, README links and release notes match the real
  assets.
- Release notes must describe the actual shipped changes and user-visible
  fixes. Never claim unverified fixes or leave placeholder copy.
- CI may retry only failed jobs from transient runner or infrastructure errors,
  with a small fixed attempt cap (three is the team default). Retries must not
  mask deterministic failures or run forever.

## Landing page defaults

- An app's canonical site is `https://<app>.mimora.dev`, with `CNAME` set to
  that host and DNS pointed at the team's Pages host when deployed through
  GitHub Pages. Record a different approved host in project-specific rules.
- Keep the landing page dependency-free static HTML/CSS/JS by default: use
  self-hosted assets and no client framework, third-party CDN or build step. If
  a product needs a different stack, record the reason and keep the page
  lightweight, accessible and fast.
- Give the landing page its own editorial identity, use the product's approved
  tagline and avoid stale language-specific claims about RTL/LTR features.
- Resolve download cards from the latest GitHub release via the API using
  matching `data-asset-suffix` values, and keep a static `/releases/latest`
  fallback that works without JavaScript. Show only current real screenshots.
- Keep `site/site.webmanifest`, `site/robots.txt`, `site/sitemap.xml` and
  `site/.nojekyll` in place where relevant, plus a current social/OG image.
- When app UI, branding or sample screenshots change, refresh curated docs
  screenshots, WebP site copies, the social image and the landing-page preview
  captures for desktop and mobile.
- The footer carries the current copyright, the official Mimora wordmark and
  link from the official website repository, and product/legal links.

## Security, privacy and data safety

- Prefer offline-first core functionality; bundle fonts, icons, logos and
  samples. Do not add analytics, trackers or telemetry without an explicit
  product requirement and disclosure. Any network feature must be purposeful
  and minimize data collection.
- Treat imported files, clipboard content, URLs and rendered markup as
  untrusted. Escape raw HTML/markup, allow-list link schemes before opening,
  validate paths and never execute imported content.
- Protect user documents, preferences and credentials. Confirm destructive or
  unsaved-data-loss actions unless recovery is guaranteed, and write files
  atomically where practical.
- Never commit secrets, tokens, signing keys, certificates or personal data.
  Avoid logging user content or credentials in normal and error paths.
- Tests and automated UI runs must use temporary settings/data directories and
  never read or modify real user preferences or documents. Document the
  isolation variable or flag in project-specific rules.
- Pin or lock dependencies and review new packages for license, maintenance and
  security before adding them.

## Verification and visual QA

Project-specific commands live in the project-specific section. Before merging
a work branch into `dev`, and again on the merge result:

1. **Build** the project with its documented command.
2. **Run tests** with the documented command. Use headless/offscreen platforms
   and temporary settings/data paths as needed. Add or update tests for changed
   logic and regressions.
3. **Smoke-test affected UI** for interface, theme, font, icon, sample or layout
   changes with the project's screenshot/automation hook. Inspect the result
   and confirm there are no unexpected runtime warnings or errors in stderr or
   logs. If an area lacks automated coverage, perform and note a manual smoke
   check.
4. **Check both themes and directions** where those features apply: dark/light
   parity, mirrored RTL chrome and content, properly shaped Arabic with
   Vazirmatn, and technical content left-to-right and left-aligned.
5. **Refresh published media** when visuals change: curated screenshots, WebP
   site copies, OG image and landing-page preview captures. Keep local/debug
   captures in temporary paths outside Git.
6. **Review the worktree**: `git status` is clean after committing and only
   intended paths were staged. Never leave generated, build or local files in
   the change.

## Documentation and README

- Keep the README accurate and current. It should cover product name, approved
  tagline/brand promise, one-line summary, Mimora ownership/copyright, palette
  and typography summary, current curated screenshots, feature highlights,
  requirements, build/run/test commands, usage/CLI/shortcuts, release/download
  links, project layout and license/third-party notices.
- Keep product docs, README, landing page, package metadata, about dialog and
  screenshots aligned when behavior or visuals change. Do not leave outdated
  claims, placeholder copy or unverifiable feature promises.
- Keep this guide current. In each app repo, `AGENTS.md` contains the shared
  baseline plus its completed project-specific section; update it whenever
  architecture, commands, release assets, packaging or product guardrails
  change.
- When this shared baseline changes, propagate the update to app repositories
  in dedicated docs work and preserve each app's project-specific section. If
  an app adapts a strong default, record what changed and why below.

## Definition of done

- [ ] Work began from up-to-date `dev` on a scoped branch and is merged back
      into `dev` with `--no-ff`; checkout is left on `dev`.
- [ ] Commits are small, logical Conventional Commits with explicit staging.
- [ ] Build and tests pass before merge and on the merge result; affected UI
      was smoke-tested; both themes, RTL/LTR and technical LTR were checked
      where relevant.
- [ ] Docs, README, curated screenshots and site assets reflect the change;
      release/version metadata is synchronized when releasing.
- [ ] Shared assets and licenses are intact and the worktree is clean.

## Project-specific rules

<!--
Replace this final section with the product's concrete profile. Keep the
baseline above intact and record any adaptation of a strong default under
"Deviations from shared defaults".
-->

### Product profile

- **Name, lowercase slug and app ID:**
- **Approved tagline or brand promise:**
- **One-line description:**
- **Canonical site, repository and download links:**
- **Approved icon/logo SVG masters and exported assets:**
- **Ownership/copyright surfaces (about, installer, store, footer, README):**

### Architecture map

```text
<path>  <responsibility>
```

### Commands

- **Setup:**
- **Build:**
- **Test:**
- **Lint / format / typecheck:**
- **Run:**
- **UI smoke / screenshot:**
- **Package / release:**
- **Test isolation and headless flags:**

### Product guardrails

- Describe product-specific architecture, data-format, compatibility, security
  and UX rules here.

### Platforms and distribution

- **Supported platforms and architectures:**
- **Package IDs and metadata locations:**
- **Release artifact names and checksum file:**
- **Release workflow, retry policy and landing-page deployment:**
- **Version source of truth and synchronized surfaces:**

### Docs, samples and screenshots

- **Bundled samples:**
- **Curated screenshots and site asset locations:**
- **Landing-page desktop/mobile preview captures:**
- **Documentation files to keep in sync:**

### Deviations from shared defaults

- None. If adapting or omitting a shared default, list what changed and why.
