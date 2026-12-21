# Maker comment (first comment on Product Hunt)

- **Where it goes:** the “First comment” box in the Product Hunt launch editor. It is posted and pinned automatically when the launch goes live.
- **Limit:** 5,000 characters. Primary version below is **2,526 characters** (recount in the Product Hunt box before publishing).
- **Release gate:** publish Eddora v1.7.0 (planned 5 January 2027) with GPL-3.0-or-later before using the open-source paragraph; the published v1.6.0 binaries predate the licence change.
- **Voice:** first person, calm, specific. Ask for feedback, never for upvotes.

---

## Primary maker comment (copy from here)

Hi Product Hunt — I'm Reza, the maker of Eddora at Mimora Team.

I built Eddora because most Markdown editors feel at home in English and awkward the moment an RTL script enters the document. Paragraphs drift, code blocks flip, and you spend more time fixing direction than writing. I wanted a small desktop editor that handled all of that quietly, with the Markdown source and the rendered page visible side by side.

Eddora is that editor. A few things it does:

• **Writing in every direction.** The preview detects direction for each block, while you can switch the editor pane between RTL and LTR whenever you like. Code blocks always stay left-to-right, even inside RTL documents.
• **A calm split view.** Write and read together. Markdown stays visible, headings and emphasis are styled in the editor, lists continue when you press Enter, and task checkboxes in the preview toggle the source.
• **Tabs that remember.** Open several documents; the next launch restores your tabs, including unsaved drafts. Clean file tabs reload from disk.
• **Diagrams without a network.** Mermaid flowcharts and sequence diagrams render offline and embed into HTML and PDF exports. No browser or WebView involved.
• **Practical details.** Light and dark Nordic themes, bundled Vazirmatn, Cormorant Garamond and JetBrains Mono, adjustable split view, scroll sync, line wrap, zoom, and self-contained HTML/PDF export.
• **Quiet by default.** No account, no telemetry, no connection needed to write. Fonts, icons, themes and examples travel with the app.

Eddora is free to download for Windows, macOS, and Linux:
https://eddora.mimora.dev/

Version 1.7.0 is out today with quick links to the community and bug reports in the title-bar menu and About dialog, Copy diagnostics for cleaner reports, and a refreshed app icon that matches the Eddora Nordic branding board.

Eddora's application code is free software under the GNU GPL v3.0 or later, with the Eddora brand assets kept under Mimora's separate trademark policy: https://github.com/mimora-team/eddora — issues, ideas and pull requests are welcome.

Mimora Team is the independent software studio behind Eddora. We care about calm interfaces and careful engineering — and we'd rather listen than guess.

If you try it, I'd love to know: what do you write in Markdown, and where does your editor get in your way? If something feels awkward or breaks, tell me here or start a thread in GitHub Discussions: https://github.com/mimora-team/eddora/discussions

Thanks for taking a look.

---

## Shorter version (if you prefer a lighter pinned comment; 772 characters)

Hi Product Hunt — I'm Reza, the maker of Eddora at Mimora Team.

Eddora is a calm desktop Markdown editor for Windows, macOS, and Linux. It keeps Markdown source and a live rendered page side by side, detects RTL/LTR direction for each preview block, lets you switch the editor pane direction, and keeps code blocks left-to-right even in RTL documents. Mermaid diagrams render offline, tabs restore unsaved drafts, and there is no account or telemetry.

It's free to download and free software under GPL-3.0-or-later: https://eddora.mimora.dev/

I'd love your feedback: what do you write in Markdown, and what would make Eddora more useful in your workflow? Bug reports and ideas are welcome here or in GitHub Discussions: https://github.com/mimora-team/eddora/discussions

---

## Open-source paragraph (included in the primary comment)

> Eddora's application code is free software under the GNU GPL v3.0 or later, with the Eddora brand assets kept under Mimora's separate trademark policy: https://github.com/mimora-team/eddora — issues, ideas and pull requests are welcome.

Publish Eddora v1.7.0 (planned 5 January 2027) carrying GPL-3.0-or-later before using this paragraph on a live launch page; the published v1.6.0 binaries predate the licence change. See Gate 1 in [`../research/product-audit.md`](../research/product-audit.md).

---

## Comment reply bank (use only when it genuinely fits; edit in your own words)

Product Hunt’s commenting guidelines ask for specific, genuine replies and discourage generic or AI-generated comments. Reply personally, answer questions directly and do not paste the same reply everywhere.

| If someone asks… | A good reply |
| :--- | :--- |
| “Is it open source?” | “Yes — Eddora’s application code is free software under the GNU GPL v3.0 or later. The source is here: https://github.com/mimora-team/eddora. The Eddora name, logo and visual identity are Mimora Team brand assets covered by a separate trademark policy, not by the GPL. (Make sure the GPL-licensed release is the one currently downloadable before saying this.)” |
| “Why not just use Obsidian / Typora / MarkText?” | “Those are good tools with different jobs. Obsidian is a knowledge base, Typora is WYSIWYG, and MarkText is an open-source WYSIWYG editor. Eddora is deliberately a smaller split-pane editor built around bidirectional writing, LTR code blocks and offline diagrams. If you need a vault or plugins, Obsidian is probably a better fit; if you write RTL and LTR, I’d love for you to try Eddora and tell me what’s missing.” |
| “Does it support LaTeX / syncing / plugins / mobile?” | “Not today. Eddora is focused on local Markdown files with a live preview on the desktop; there is no cloud sync, mobile app, plugin system or math rendering in v1.7.0. If one of those is essential for you, I’d rather be honest than have you install it expecting them.” |
| “What about custom fonts / themes?” | “Right now Eddora bundles Vazirmatn, Cormorant Garamond and JetBrains Mono, with light/dark themes and 11–24 px zoom. There isn’t a font picker or custom CSS yet — that’s a fair request; what fonts would you want to use?” |
| “Windows/macOS gave me a warning.” | “That’s expected for now: the Windows installer and macOS builds aren’t commercially code-signed/notarized yet. The files are from the official GitHub release; on macOS use the DMG for your chip (Apple silicon or Intel). Linux Flatpak is the smoothest path today. If the prompt blocks you, tell me your OS and I’ll help you through it.” |
| “How is it different from Typora?” | “Typora hides the source and aims for WYSIWYG. Eddora keeps Markdown visible beside the rendered page, so you can edit either side of a mixed-direction document and see the structure. It’s free to download and built around RTL/LTR plus offline Mermaid; if you prefer WYSIWYG, Typora is a strong choice.” |
| “No upvote request?” (someone asks how to help) | “Thank you! Try it and tell me what works or breaks — or share it with someone who writes in both directions. A comment here helps more than a drive-by vote.” |
| “Arabic / Persian support?” | “Yes — Vazirmatn is bundled for Arabic and Persian, the preview detects direction per block, and the editor pane can be set to RTL. The interface itself stays in English; the Arabic example document is in the examples folder beside the app. If you try it in your language, I’d love to hear how the shaping and alignment feel.” |

---

## Publishing notes

- Re-measure the primary comment in the Product Hunt box before launch. Counts are checked in [`../README.md`](../README.md) and [`launch/checklist.md`](../launch/checklist.md).
- Keep the comment in plain language; short paragraphs and bullets are easier to scan on a launch page.
- Do not ask for upvotes anywhere in the comment or replies. Do not offer anything in exchange for votes.
- When comments come in, reply as a person. If you do not know an answer, say so and follow up after testing.
