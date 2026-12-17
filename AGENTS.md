# AGENTS.md — Eddora contributor and agent guide

This file is the working agreement for every human or automated contributor to
this repository. Read it before touching branches, code, branding or docs. The
Git rules below are mandatory.

## Project

**Eddora** is a desktop Markdown editor built with **Qt 6 and QML**, with
first-class right-to-left (RTL) writing support. Its brand promise is
`WRITE • ORGANIZE • EXPLORE`: a calm Nordic interface with an ivory-paper
preview, deep Nordic blue surfaces and restrained rune-gold details.

Core capabilities:

- Live Markdown preview: headings, paragraphs, emphasis, links, block quotes,
  nested lists, task lists, GFM tables, images, rules and code blocks.
- Code blocks are **always LTR** (left-to-right) and left-aligned, even inside
  an RTL document.
- RTL support: `Auto`, `RTL` and `LTR` modes; mirrored chrome, preview and
  dialogs; Vazirmatn for UI and RTL prose; Arabic is the reference RTL language
  for samples, docs and screenshots.
- Dark and light themes with persisted preferences.
- Desktop features: file open/save/save as, recents, unsaved-changes guard,
  drag and drop, formatting toolbar, shortcuts, zoom, wrap toggle and a
  draggable editor/preview splitter.

## Git workflow (mandatory)

### Branch model

- **`main` is release-only.**
  - Never develop, refactor, rename, format or “quickly fix” directly on `main`.
  - `main` advances only when a release is actually being prepared: merge the
    tested `dev` branch into `main` with `--no-ff`, then create an annotated
    release tag (`vX.Y.Z`).
  - Do not merge feature branches directly into `main`.
- **`dev` is the integration and working branch.**
  - Every feature, fix and documentation task starts from up-to-date `dev` and
    is merged back into `dev`.
  - `dev` must build and pass its tests after every feature merge.
  - Leave the checkout on `dev` when a task is finished.
- **Feature branches** use `feature/<short-kebab-name>` (or `fix/<...>`,
  `docs/<...>` for non-feature work).
  - One branch = one coherent feature or concern.
  - **A feature branch must contain several small, logical commits** — do not
    squash a feature into one giant commit. Split by concern (for example:
    assets, implementation, tests, docs).
  - Merge completed feature branches into `dev` with **`--no-ff`** so the
    feature topology and its individual commits remain visible in history.
  - Merged feature branches may be kept locally for inspection; do not reuse
    them for new work.

### Day-to-day feature workflow

```bash
# 1. Start from the integration branch
git switch dev
git pull --ff-only            # when a remote is configured

# 2. Create the feature branch
git switch -c feature/<name> dev

# 3. Make several focused commits (see commit rules below)
git add <paths>
git commit -m "feat(scope): ..."

# 4. Verify the feature branch (build, tests, UI screenshots if visual)

# 5. Integrate back into dev with a true merge commit
git switch dev
git merge --no-ff feature/<name> -m "Merge feature/<name> into dev"

# 6. Re-run verification on the merge result and push dev
```

### Release workflow

Only perform a release when the task says a release is prepared (or the user
asks for one). A release promotes the tested `dev` state, not an arbitrary
feature branch:

```bash
# preconditions: dev is green, working tree clean, screenshots/docs current
git switch main
git merge --no-ff dev -m "chore(release): vX.Y.Z"
git tag -a vX.Y.Z -m "Eddora vX.Y.Z"
git switch dev
git push origin dev main --tags
```

- Create the annotated tag on the release merge commit on `main`.
- Never rewrite published history or force-push `main`.
- If `origin` is unavailable, stop after creating local commits and report that
  nothing could be pushed.

## Commit conventions

- Use **Conventional Commits**: `feat(scope):`, `fix(scope):`, `docs(scope):`,
  `test(scope):`, `build(scope):`, `chore(scope):`, `refactor(scope):`,
  `style(scope):`, `perf(scope):`.
- Write the subject in the imperative mood, lower-case after the prefix, no
  trailing period, ideally 72 characters or fewer.
- Use the body to explain **why** and any behaviour that is not obvious from
  the diff. Wrap body lines at 72 characters.
- Keep each commit to one logical change. Do not mix a rename, a theme change,
  new screenshots and unrelated cleanup in the same commit.
- Stage explicit paths (`git add <paths>`) rather than blindly staging
  everything. Never commit `build/`, `screenshots/`, IDE files, logs, local
  test artifacts or secrets.
- Commit documentation and screenshots with the feature they describe, or in
  a dedicated docs feature branch when they are a cross-cutting refresh.
- Rewriting `main` or `dev` history is forbidden. Do not amend or force-push
  commits that have already been pushed.

## Required verification

Before merging a feature branch into `dev`, and again on the merge result:

1. **Build** the desktop target with the active build directory:
   `cmake --build build`.
2. **Run tests**: `ctest --test-dir build --output-on-failure`. The Qt Test
   suite covers Markdown parsing, LTR code output, RTL detection and file
   round-trips.
3. **Smoke-test the running UI** when QML, theme, fonts, icons or samples
   changed. Use the built-in screenshot hook and inspect the resulting PNG:
   ```powershell
   .\build\eddora.exe --sample ar --theme dark --view split --size 1360x860 `
     --screenshot <temp-path>\shot.png
   ```
   Stderr must be empty. The `--eval "<qml expression>"` hook can capture
   states such as `openBrandMenu()`, `aboutOpen=true`, or a dirty-document
   confirm dialog.
4. **Check RTL and LTR**: mirroring must be correct in RTL; code blocks must
   remain left-to-right and left-aligned; Arabic text must use Vazirmatn with
   proper shaping.
5. **Check the worktree** is clean (`git status`) and only intended files are
   staged.

