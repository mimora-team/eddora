# Welcome to Eddora

Eddora is a calm, focused Markdown editor built with **Qt and QML**, shaped by Nordic clarity and an ivory-paper preview. It gives right-to-left languages the same care as English: switch the direction control to **RTL** (or leave it on **Auto**) and the interface, typography, and editor alignment follow the text.

> Good tools disappear while you write. Eddora keeps the preview close, the chrome quiet, and your words in focus.

---

## Why you might like it

- First-class **RTL support** with automatic direction detection
- Live preview with *rich* typography and [safe links](https://www.markdownguide.org/)
- Code blocks that always stay **left-to-right**, even in Arabic documents
- Nordic light and dark themes, with Vazirmatn for Arabic prose, Cormorant Garamond for display headings and JetBrains Mono for code
- A draggable split view that mirrors itself when you switch to RTL

## A small checklist

- [x] Open a Markdown file or start from this sample
- [x] Try the direction control in the title bar
- [ ] Drag the splitter to make room for the preview
- [ ] Write something worth keeping

## Code stays LTR

```typescript
type Theme = "light" | "dark";

function greet(name: string, theme: Theme): string {
  const prefix = theme === "dark" ? "🌙" : "☀️";
  return `${prefix} Hello, ${name}!`;
}

console.log(greet("writer", "dark"));
```

```bash
# Formatting shortcuts in Eddora
Ctrl+B  # bold
Ctrl+I  # italic
Ctrl+E  # inline code
```

## A compact reference table

| Markdown | Result | Notes |
| :--- | :---: | ---: |
| `**text**` | **bold** | inline |
| `*text*` | *italic* | inline |
| `` `code` `` | `code` | monospaced |
| `> quote` | block quote | can nest |

## Quoting a thought

> Simplicity is not the absence of clutter; it is the presence of clarity.
>
> — A well-designed editor

### Keyboard shortcuts

| Action | Shortcut |
| :--- | :---: |
| Switch view | `Ctrl+1`, `Ctrl+2`, `Ctrl+3` |
| Cycle direction | `Ctrl+Shift+X` |
| Toggle theme | `Ctrl+Shift+D` |
| Zoom text | `Ctrl+=` / `Ctrl+-` |

Use the **Auto | RTL | LTR** control in the header to tell the whole application which way your document should flow. Try writing a line of Arabic in this English document and press `Ctrl+Shift+X` to see the layout mirror itself.
