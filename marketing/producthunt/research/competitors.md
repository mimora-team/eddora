# Competitor and market research

**Research date:** 2026-12-20
**Method:** direct review of each competitor’s public website and, where applicable, its GitHub repository/API metadata. Product Hunt product pages were not retrievable from this environment (Cloudflare challenge); links are provided for a five-minute manual check before launch. No Product Hunt vote counts, launch dates or outcomes are asserted here because they could not be verified on the day of research.

---

## 1. The market in one view

Eddora sits in the **desktop Markdown editing** category, not the broader “all-in-one workspace” category. Three clusters matter:

1. **Focused Markdown editors** — Typora, MarkText, ghostwriter, iA Writer, Eddora. The job is: open a file, write Markdown comfortably, preview/export it, stay out of the way.
2. **Knowledge and note suites** — Obsidian, Joplin, Zettlr. The job is bigger: vaults/notes, linking, plugins, sync, research or publication workflows. Markdown is the storage format, but the product is a system.
3. **General document tools** — Word/Google Docs/Notion. They are alternatives in the broadest sense, but not direct competitors for a Markdown-first launch message.

Eddora should compete in cluster 1 and borrow **only one** differentiator from cluster 2: doing bidirectional (RTL/LTR) documents properly. It should not pretend to be a PKM system, an academic workbench or a plugin platform.

---

## 2. Competitor snapshots

| Product | Positioning | Primary audience | Strongest capabilities | Pricing / licence (verified) | Observable go-to-market | Product Hunt link to verify |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Obsidian** | “Sharpen your thinking.” Private, flexible app for thoughts; local-first knowledge base. | Knowledge workers, note-takers, writers building a second brain. | Local Markdown files, links/graph, Canvas, thousands of community plugins and themes, paid Sync and Publish, enterprise. | Free for personal use; paid Sync, Publish and commercial options. Proprietary. | Product and community-led: plugin ecosystem, forum/Discord, creator content, local-first privacy story. | [producthunt.com/products/obsidian](https://www.producthunt.com/products/obsidian) |
| **Typora** | “A minimal Markdown editor” / “Readable & Writable”; removes the preview window and source noise. | Writers who want WYSIWYG Markdown and polished export. | Seamless live preview, math (MathJax), Mermaid/flowchart, tables, images, themes, PDF/Word/LaTeX/ePub export, outline, focus/typewriter modes. | Paid: US$14.99, 15-day trial, up to 3 devices. Proprietary. | Long-standing category incumbent; design/minimalism, themes, direct purchase, strong SEO and word of mouth. | [producthunt.com/products/typora](https://www.producthunt.com/products/typora) |
| **MarkText** | “Next generation markdown editor” — simple, elegant, open-source, focused on speed and usability. | Free/open-source users wanting a Typora-like WYSIWYG editor. | Realtime WYSIWYG preview, CommonMark/GFM and selective Pandoc Markdown, KaTeX math, front matter, multiple themes, source/focus/typewriter modes, HTML/PDF export. | Free, MIT. Electron app. | GitHub-first open-source community; **~65.1k GitHub stars** (2026-12-20 snapshot). | [producthunt.com/products/mark-text](https://www.producthunt.com/products/mark-text) |
| **Zettlr** | “Your One-Stop Publication Workbench” — from idea to publication. | Academics, researchers, journalists, students. | Reference-manager integration (Zotero, JabRef, Juris-M), 9,000+ citation styles, Pandoc export/templates, Zettelkasten, snippets, custom CSS, Mermaid/KaTeX, projects/workspaces. | Free, GPL-3.0. Electron app. **~14.0k stars** (2026-12-20). | University/research community, documentation, donations/supporters, long-form publishing workflows. | [producthunt.com/products/zettlr](https://www.producthunt.com/products/zettlr) |
| **ghostwriter** | “No excuses. No distractions. Just write.” Distraction-free Markdown writing. | Long-form writers, novelists, minimalists, KDE/Linux users. | Clean drafting UI, live HTML preview, outline, focus mode, Hemingway mode (disables Backspace/Delete), session/document statistics, themes, Pandoc/MultiMarkdown/CommonMark export, MathJax. | Free, GPL-3.0, KDE project. | KDE community and Linux distribution channels; long-running (est. 2015), low-marketing, reputation-led. | [producthunt.com/products/ghostwriter](https://www.producthunt.com/products/ghostwriter) |
| **iA Writer** | “Keep your hands on the keys and your mind in the text.” Minimal, focused writing tool. | Prose writers, journalists, authors, Apple-first users. | Focus Mode, Syntax Highlight, Style Check, parts-of-speech highlighting, plain-text Markdown files, fast launch, iPhone/iPad/Mac/Windows apps; Linux previewed in Dec 2026. | Paid with 7-day trial; proprietary. | Design-led brand, Apple Design Awards/press, ecosystem across devices, long-form brand content. | [producthunt.com/products/ia-writer](https://www.producthunt.com/products/ia-writer) |
| **Joplin** | “Free your notes” — privacy-focused, open-source note-taking with sync. | Note-takers wanting open source, sync and E2EE across devices. | Notes/to-dos, multimedia, web clipper, plugins, E2EE sync with Joplin Cloud/Dropbox/OneDrive/WebDAV, desktop + mobile + terminal. | Free and open source; paid Joplin Cloud. **~57.7k stars** (2026-12-20). | Open-source community, privacy/E2EE message, app stores, plugin ecosystem, cloud upsell. | [producthunt.com/products/joplin](https://www.producthunt.com/products/joplin) |

Other editors (Ulysses, Bear, Craft, Left, StackEdit, Notable, Logseq) are adjacent context; they are not needed for the launch narrative and mostly compete on note systems, Apple-only polish or web/Markdown preview.

---

## 3. What each competitor teaches Eddora

### Obsidian

- **Wins on:** ecosystem, extensibility, identity (“second brain”), plugins, community.
- **Leaves open:** people who do not want a vault, graph or plugin setup; people who want a straightforward file editor with a rendered preview; multilingual writers whose RTL workflow is not the centre of the PKM conversation.
- **Eddora contrast:** a small, deliberate editor for the document in front of you — no vault, no plugins, no account. Never frame Obsidian as “too complicated”; frame Eddora as choosing a narrower job.

### Typora

- **Wins on:** polished WYSIWYG Markdown with no separate preview; category default for paid minimal Markdown writing.
- **Leaves open:** users who prefer source + rendered page visible at once; users who want a free option; bidirectional documents are not Typora’s headline. Do not claim Typora lacks RTL; simply say Eddora is built around the split view and bidirectional text from day one.
- **Eddora contrast:** explicit source and preview side by side, manual editor direction + per-block preview direction, LTR code blocks, offline Mermaid, free download.

### MarkText

- **Wins on:** free/open-source WYSIWYG editing and a large GitHub community; feature-rich Typora alternative.
- **Leaves open:** RTL/mixed-direction authoring as a first-class design concern; a native Qt/QML desktop implementation rather than Electron (secondary technical point only); tabbed sessions with draft restore.
- **Eddora contrast:** Both are free and open source, so compare on experience and licence style: MarkText is MIT-licensed WYSIWYG on Electron; Eddora is GPL-3.0-or-later with a split source+preview view, bidirectional writing, offline diagrams and tabbed sessions. Respect both choices and avoid calling either one “better” without context.

### Zettlr

- **Wins on:** academic citations, Pandoc workflows, Zettelkasten, publication profiles.
- **Leaves open:** writers who want a simpler Markdown editor without citation managers or academic machinery.
- **Eddora contrast:** do not compete on citations or Pandoc; Eddora is for drafting and reading Markdown documents, not managing a research library. If a user needs citations, point them to Zettlr honestly.

### ghostwriter

- **Wins on:** pure distraction-free drafting, focus/Hemingway modes, KDE/Linux credibility, stats.
- **Leaves open:** multi-tab sessions and draft restore, clickable task lists, Mermaid diagrams, self-contained HTML/PDF export, built-in bidirectional workflow, modern cross-platform packaging.
- **Eddora contrast:** “calm” does not mean feature-empty: Eddora pairs a quiet Nordic workspace with practical document tools. Respect ghostwriter’s minimalist craft; do not caricature it.

### iA Writer

- **Wins on:** brand, typography, focus tools, multi-device ecosystem, design awards.
- **Leaves open:** Windows/Linux users wanting the same care without a paid subscription/upgrade cycle; live split preview; RTL/LTR mixed documents; offline diagrams.
- **Eddora contrast:** shared belief in calm, typography-led writing, different platform and workflow focus. Avoid attacking iA’s pricing or Apple heritage.

### Joplin

- **Wins on:** open-source privacy, sync/E2EE, mobile apps, plugins, note capture.
- **Leaves open:** it is a note-taking system, not a focused Markdown file editor; live split preview and RTL layout are not its core promise.
- **Eddora contrast:** local Markdown files, no account/sync complexity, focused editor + preview. Eddora does not sync; say so honestly.

---

## 4. Eddora’s realistic niche

**Category:** Desktop Markdown editor.
**Niche:** *The calm, bidirectional Markdown editor for the desktop.*

**Who it is for (in priority order):**

1. **Bilingual and multilingual writers** who regularly write Arabic, Persian, Hebrew, or mixed RTL/LTR documents alongside English — students, technical writers, documentation authors, translators, journalists.
2. **Developers and technical writers** who write Markdown documentation with code blocks and Mermaid diagrams and need code to stay LTR inside any document.
3. **Writers who dislike heavy PKM suites and WYSIWYG-only editing** — they want a visible source pane, a rendered page, tabs that reopen, and no account or plugin setup.
4. **Linux/Windows/macOS users looking for a free, calm desktop Markdown editor** that is not a web app or Electron-first note system.

**Why someone would choose Eddora over the alternatives:**

- **Bidirectional work is the default, not a plugin or theme.** The preview detects direction per block; the editor pane can be switched manually; mixed-direction documents render naturally; code stays LTR.
- **Source and page together.** The split view keeps Markdown portable while showing the reading experience; the editor still styles Markdown while keeping markers visible.
- **Offline diagrams.** Mermaid diagrams render to SVG offline and embed into HTML/PDF exports, with no browser/WebView or network dependency.
- **A practical desktop editor.** Tabs restore unsaved drafts, list continuation and task checkboxes work, scroll sync and line wrap are one click away, and HTML/PDF export is built in.
- **A distinct, calm identity.** Nordic night/daylight themes, ivory paper preview, restrained rune-gold details, bundled Vazirmatn/Cormorant Garamond/JetBrains Mono — a workspace people remember visually.
- **No account, no telemetry.** It works on a plane; nothing needs to be signed up for or switched off.

**What Eddora is not:**

- Not a replacement for Obsidian’s vault/plugins, Zettlr’s citation/Pandoc workbench, Joplin’s sync, or Typora’s WYSIWYG approach.
- Free and open source under GPL-3.0-or-later (application code; brand assets remain under `TRADEMARK.md`); v1.7.0, planned for 5 January 2027, will ship the licence before open-source claims are used publicly.
- Not a “best editor for everyone” product. It earns a clear place with people whose writing crosses direction boundaries or who value a quiet split-pane desktop workflow.

---

## 5. Differentiation test for every launch asset

Before publishing any copy, ask:

1. Does it say **what Eddora is** in the first line (desktop Markdown editor)?
2. Does it name **one concrete difference** (bidirectional editing + LTR code, offline diagrams, calm split view)?
3. Could the same sentence be pasted onto Obsidian’s, Typora’s or MarkText’s website? If yes, rewrite it.
4. Is every feature claim traceable to v1.7.0 (`research/product-audit.md`)?
5. Does it describe the licence accurately — GPL-3.0-or-later for code, separate brand assets — and only after the GPL-licensed release is published?

---

## Sources

**Product Hunt guidance and pages**
- Product Hunt Help Center — Launch Guide: https://help.producthunt.com/en/collections/19793093-launch-guide
- Product Hunt product pages (manual verification): https://www.producthunt.com/products/obsidian · https://www.producthunt.com/products/typora · https://www.producthunt.com/products/mark-text · https://www.producthunt.com/products/zettlr · https://www.producthunt.com/products/ghostwriter · https://www.producthunt.com/products/ia-writer · https://www.producthunt.com/products/joplin

**Competitor websites and repositories (accessed 2026-12-20)**
- Obsidian: https://obsidian.md/ and https://obsidian.md/pricing
- Typora: https://typora.io/
- MarkText: https://github.com/marktext/marktext (README; MIT licence; 65.1k stars via GitHub API)
- Zettlr: https://www.zettlr.com/ and https://github.com/Zettlr/Zettlr (GPL-3.0; 14,047 stars via GitHub API)
- ghostwriter: https://ghostwriter.kde.org/
- iA Writer: https://ia.net/writer and https://ia.net/topics/ia-writer-for-linux (Dec 16, 2026 Linux preview)
- Joplin: https://joplinapp.org/ and https://github.com/laurent22/joplin (57,719 stars via GitHub API)

**Eddora internal sources**
- [`research/product-audit.md`](product-audit.md) · [`README.md`](../../../README.md) · [`site/index.html`](../../../site/index.html)
