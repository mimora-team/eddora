#!/usr/bin/env python3
"""Build the Eddora Product Hunt visual assets from real app captures.

Everything in visuals/assets/gallery/ and visuals/assets/thumbnail-240.png is
derived from files already in the repository:

  docs/screenshots/*.png                    real Eddora app captures
  resources/icons/eddora-512.png            Eddora app icon (board-faithful master,
                                            derived from the branding board)
  resources/fonts/*.ttf                     bundled fonts (Vazirmatn,
                                            Cormorant Garamond, JetBrains Mono)
  site/assets/mimora/wordmark-dark.webp     official Mimora wordmark (dark bg)
  visuals/assets/source/write-mode-light.png  real capture made with the app's
                                              --screenshot flag; see README

The thumbnail and gallery headers use the vector-derived
resources/icons/eddora-512.png so feather edges stay crisp and match the app.

Output sizes follow Product Hunt's current submission guidance (1270x760
gallery images; 240x240 logo). Nothing here invents UI or edits app code.

Usage (from repository root):
    python marketing/producthunt/visuals/build_gallery.py
"""

from __future__ import annotations

from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
ASSETS = HERE / "assets"
GALLERY_OUT = ASSETS / "gallery"
SOURCE = ASSETS / "source"
DOCS_SHOTS = ROOT / "docs" / "screenshots"
FONTS = ROOT / "resources" / "fonts"
ICON_SOURCE = ROOT / "resources" / "icons" / "eddora-512.png"
MASTER_ICON = SOURCE / "eddora-icon-512.png"
MIMORA = ROOT / "site" / "assets" / "mimora"

W, H = 1270, 760
S = 2  # Supersample at 2x, then downsample with Lanczos for clean type.

# Brand tokens from qml/Theme.qml and docs/Eddora Nordic App Branding Board.png
NORDIC_BLUE = (11, 45, 75)
FJORD_BLUE = (74, 124, 166)
IVORY = (247, 246, 241)
IVORY_BRIGHT = (250, 247, 238)
STONE = (107, 114, 128)
RUNE_GOLD = (212, 175, 55)
GOLD_TEXT = (220, 192, 94)
TEXT_MUTED = (184, 199, 214)
TEXT_FAINT = (140, 162, 181)
NIGHT_TOP = (7, 27, 45)
NIGHT_BOTTOM = (4, 16, 28)


def px(value: float) -> int:
    return int(round(value * S))


def font(name: str, size: float) -> ImageFont.FreeTypeFont:
    return ImageFont.truetype(str(FONTS / name), px(size))


F_KICKER = font("JetBrainsMono-Medium.ttf", 12.5)
F_MICRO = font("JetBrainsMono-Medium.ttf", 10.5)
F_BODY = font("Vazirmatn-Regular.ttf", 17.5)
F_BODY_SMALL = font("Vazirmatn-Regular.ttf", 16.5)
F_WORDMARK = font("CormorantGaramond-Bold.ttf", 30)
F_HEADLINE = font("CormorantGaramond-Bold.ttf", 56)
F_HEADLINE_SMALL = font("CormorantGaramond-Bold.ttf", 52)
F_TAGLINE = font("CormorantGaramond-SemiBold.ttf", 18)


def tracking(draw: ImageDraw.ImageDraw, xy, text: str, fnt, fill, extra: float):
    """Draw text with tracked letter spacing (Pillow has no letter-spacing)."""
    x, y = xy
    for char in text:
        draw.text((x, y), char, font=fnt, fill=fill, anchor="la")
        x += fnt.getlength(char) + px(extra)


def tracked_width(text: str, fnt, extra: float) -> float:
    return sum(fnt.getlength(char) + px(extra) for char in text)


def background() -> Image.Image:
    """Deep Nordic night gradient with a quiet fjord glow and gold warmth."""
    small_w, small_h = 254, 152
    bg = Image.new("RGB", (small_w, small_h))
    pixels = bg.load()
    for y in range(small_h):
        ny = y / (small_h - 1)
        for x in range(small_w):
            nx = x / (small_w - 1)
            # vertical navy gradient
            r = NIGHT_TOP[0] + (NIGHT_BOTTOM[0] - NIGHT_TOP[0]) * ny
            g = NIGHT_TOP[1] + (NIGHT_BOTTOM[1] - NIGHT_TOP[1]) * ny
            b = NIGHT_TOP[2] + (NIGHT_BOTTOM[2] - NIGHT_TOP[2]) * ny
            # fjord glow behind the screenshot side
            d2 = ((nx - 0.86) / 0.55) ** 2 + ((ny - 0.28) / 0.75) ** 2
            glow = max(0.0, 1.0 - d2) ** 2 * 0.30
            r += (FJORD_BLUE[0] - r) * glow
            g += (FJORD_BLUE[1] - g) * glow
            b += (FJORD_BLUE[2] - b) * glow
            # barely-there gold warmth at the bottom-left
            dg = ((nx - 0.02) / 0.45) ** 2 + ((ny - 1.02) / 0.5) ** 2
            warmth = max(0.0, 1.0 - dg) ** 2 * 0.055
            r += (RUNE_GOLD[0] - r) * warmth
            g += (RUNE_GOLD[1] - g) * warmth
            b += (RUNE_GOLD[2] - b) * warmth
            pixels[x, y] = (int(r), int(g), int(b))
    return bg.resize((px(W), px(H)), Image.Resampling.BICUBIC).convert("RGBA")


def wrapped_lines(draw: ImageDraw.ImageDraw, text: str, fnt, max_width: int) -> list[str]:
    words = text.split()
    lines: list[str] = []
    current = ""
    for word in words:
        candidate = f"{current} {word}".strip()
        if draw.textlength(candidate, font=fnt) <= max_width or not current:
            current = candidate
        else:
            lines.append(current)
            current = word
    if current:
        lines.append(current)
    return lines


def draw_paragraph(draw: ImageDraw.ImageDraw, x: int, y: int, text: str, fnt, fill,
                   max_width: int, line_height: float) -> int:
    for line in wrapped_lines(draw, text, fnt, max_width):
        draw.text((x, y), line, font=fnt, fill=fill, anchor="la")
        y += px(line_height)
    return y


def rounded_mask(size: tuple[int, int], radius: int) -> Image.Image:
    mask = Image.new("L", size, 0)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, size[0] - 1, size[1] - 1), radius=radius, fill=255)
    return mask


def paste_screenshot(canvas: Image.Image, image: Image.Image, x: float, y: float,
                     width: float | None = None, height: float | None = None,
                     radius: float = 12) -> tuple[int, int, int, int]:
    """Paste a real screenshot with rounded corners, soft shadow and hairline."""
    image = image.convert("RGB")
    if width is not None:
        w = px(width)
        h = max(1, round(w * image.height / image.width))
    elif height is not None:
        h = px(height)
        w = max(1, round(h * image.width / image.height))
    else:
        raise ValueError("width or height required")
    left, top = px(x), px(y)
    shot = image.resize((w, h), Image.Resampling.LANCZOS).convert("RGBA")

    # shadow layer
    pad = px(34)
    shadow = Image.new("RGBA", (w + pad * 2, h + pad * 2), (0, 0, 0, 0))
    sd = ImageDraw.Draw(shadow)
    sd.rounded_rectangle((pad, pad + px(12), pad + w, pad + h + px(12)),
                         radius=px(radius), fill=(0, 10, 20, 175))
    shadow = shadow.filter(ImageFilter.GaussianBlur(px(16)))
    canvas.alpha_composite(shadow, (left - pad, top - pad))

    # rounded screenshot + hairline border
    mask = rounded_mask((w, h), px(radius))
    canvas.paste(shot, (left, top), mask)
    border = ImageDraw.Draw(canvas)
    border.rounded_rectangle((left, top, left + w - 1, top + h - 1),
                             radius=px(radius), outline=(247, 246, 241, 58), width=max(2, px(1)))
    return left, top, w, h


def draw_chrome(draw: ImageDraw.ImageDraw, index: int, top_right: str = "A PRODUCT OF MIMORA TEAM"):
    """Consistent header and footer for every gallery card."""
    # Header: Eddora icon + wordmark, small parent-brand line on the right.
    icon = Image.open(MASTER_ICON).convert("RGBA")
    icon = icon.resize((px(36), px(36)), Image.Resampling.LANCZOS)
    draw._image.alpha_composite(icon, (px(64), px(38)))
    draw.text((px(112), px(34)), "Eddora", font=F_WORDMARK, fill=IVORY_BRIGHT, anchor="la")

    if top_right:
        tw = tracked_width(top_right, F_MICRO, 1.3)
        tracking(draw, (px(W) - px(64) - tw, px(49)), top_right, F_MICRO, TEXT_FAINT, 1.3)

    # Footer: brand promise and URL (cards without a custom Mimora block).
    if index != 7:
        draw.line((px(64), px(688), px(88), px(688)), fill=RUNE_GOLD, width=max(2, px(1)))
        tracking(draw, (px(64), px(700)), "WRITE  ·  ORGANIZE  ·  EXPLORE", F_MICRO, GOLD_TEXT, 1.25)
        tracking(draw, (px(64), px(721)), "EDDORA.MIMORA.DEV", F_MICRO, TEXT_FAINT, 1.25)


def draw_copy(draw: ImageDraw.ImageDraw, index: int, kicker: str, headline: str,
              body: str, text_width: float = 360, headline_size: float = 56,
              top: float = 160) -> None:
    # kicker with small gold diamond
    kx, ky = px(64), px(top)
    diamond = px(5)
    cx, cy = kx + diamond, ky + px(8)
    draw.polygon([(cx, cy - diamond), (cx + diamond, cy), (cx, cy + diamond), (cx - diamond, cy)],
                 fill=RUNE_GOLD)
    tracking(draw, (kx + px(18), ky), kicker, F_KICKER, GOLD_TEXT, 1.15)

    # headline (explicit line breaks keep balanced rags; auto-fit keeps a clean
    # gutter before the screenshot so type never collides with the frame)
    size = headline_size
    while size > 44 and any(
        F_HEADLINE.getlength(line) * (size / 56.0) > px(text_width)
        for line in headline.split("\n")
    ):
        size -= 1
    hfont = ImageFont.truetype(
        str(FONTS / "CormorantGaramond-Bold.ttf"), px(size)
    )
    hy = ky + px(34)
    for line in headline.split("\n"):
        draw.text((px(64), hy), line, font=hfont, fill=IVORY_BRIGHT, anchor="la")
        hy += px(size * 1.00)

    # supporting paragraph
    by = hy + px(20)
    draw_paragraph(draw, px(64), by, body, F_BODY, TEXT_MUTED, px(text_width), 28)


def new_canvas() -> Image.Image:
    return background()


def save(canvas: Image.Image, name: str) -> None:
    GALLERY_OUT.mkdir(parents=True, exist_ok=True)
    final = canvas.convert("RGB").resize((W, H), Image.Resampling.LANCZOS)
    out = GALLERY_OUT / name
    final.save(out, format="PNG", optimize=True)
    size_kb = out.stat().st_size / 1024
    print(f"wrote {out.relative_to(ROOT)} ({size_kb:.0f} KB)")


def load_shot(name: str) -> Image.Image:
    return Image.open(DOCS_SHOTS / name).convert("RGB")


def card_landscape(filename: str, index: int, kicker: str, headline: str, body: str,
                   source: Path | Image.Image, text_width: float = 360) -> None:
    canvas = new_canvas()
    draw = ImageDraw.Draw(canvas)
    draw_chrome(draw, index)
    draw_copy(draw, index, kicker, headline, body, text_width=text_width)
    image = Image.open(source) if isinstance(source, Path) else source
    paste_screenshot(canvas, image, x=452, y=128, width=754)
    save(canvas, filename)


def main() -> None:
    # Keep a 512px copy of the repository icon master for the gallery cards
    # and thumbnail. draw_chrome() loads MASTER_ICON from this folder.
    SOURCE.mkdir(parents=True, exist_ok=True)
    master_icon = Image.open(ICON_SOURCE).convert("RGBA")
    master_icon.save(MASTER_ICON, format="PNG", optimize=True)
    print(f"wrote {MASTER_ICON.relative_to(ROOT)} ({MASTER_ICON.stat().st_size / 1024:.0f} KB)")

    # --- 01: Hero ---------------------------------------------------------
    card_landscape(
        "01-hero-workspace.png", 1,
        "01 / 07  ·  THE WORKSPACE",
        "A calm Markdown\neditor for every\ndirection.",
        "Write in Markdown with a live preview that handles RTL and LTR in the same document.",
        load_shot("dark-rtl.png"),
    )

    # --- 02: Focused split workspace -------------------------------------
    card_landscape(
        "02-split-workspace.png", 2,
        "02 / 07  ·  FOCUSED EDITING",
        "Source on one side.\nRendered page on\nthe other.",
        "Smart list continuation, clickable checklists and tabs that reopen where you left off.",
        load_shot("light-ltr.png"),
    )

    # --- 03: Bidirectional details (portrait screenshot) ------------------
    canvas = new_canvas()
    draw = ImageDraw.Draw(canvas)
    draw_chrome(draw, 3)
    draw_copy(
        draw, 3,
        "03 / 07  ·  BIDIRECTIONAL BY DESIGN",
        "Right-to-left\nprose. Left-to-right\ncode.",
        "The preview detects direction per block. Headings, lists, quotes and tables follow the text; code stays LTR.",
        text_width=366, headline_size=54, top=148,
    )
    paste_screenshot(canvas, load_shot("light-features-rtl.png"), x=506, y=34, height=690)
    save(canvas, "03-bidirectional.png")

    # --- 04: Direction control -------------------------------------------
    card_landscape(
        "04-direction-control.png", 4,
        "04 / 07  ·  YOUR WRITING DIRECTION",
        "You set the editor.\nThe preview follows\nthe text.",
        "Switch the editor pane between RTL and LTR whenever you like. The preview follows each block automatically.",
        load_shot("forced-rtl-english.png"),
    )

    # --- 05: Offline Mermaid diagrams ------------------------------------
    card_landscape(
        "05-mermaid-offline.png", 5,
        "05 / 07  ·  DIAGRAMS, OFFLINE",
        "Mermaid diagrams\nwithout leaving\nEddora.",
        "Flowcharts and sequence diagrams render to crisp SVG offline, then embed in HTML and PDF exports.",
        load_shot("light-mermaid.png"),
    )

    # --- 06: Themes & typography (paired screenshots) --------------------
    canvas = new_canvas()
    draw = ImageDraw.Draw(canvas)
    draw_chrome(draw, 6)
    draw_copy(
        draw, 6,
        "06 / 07  ·  THEMES & TYPOGRAPHY",
        "Nordic night.\nNordic daylight.",
        "Deep blue and ivory, or warm paper and Nordic ink — with bundled fonts for Latin and Arabic script.",
        text_width=360, headline_size=54, top=160,
    )
    paste_screenshot(canvas, load_shot("dark-rtl.png"), x=442, y=38, width=546)
    paste_screenshot(canvas, load_shot("light-ltr.png"), x=648, y=378, width=546)
    save(canvas, "06-themes-typography.png")

    # --- 07: Offline, private, and made by Mimora ------------------------
    canvas = new_canvas()
    draw = ImageDraw.Draw(canvas)
    draw_chrome(draw, 7)
    draw_copy(
        draw, 7,
        "07 / 07  ·  OFFLINE & PRIVATE",
        "Your writing\nstays with you.",
        "No account. No telemetry. No connection needed to write. Eddora is made by Mimora Team, an independent software studio.",
        text_width=360, headline_size=56, top=142,
    )
    write_mode = SOURCE / "write-mode-light.png"
    paste_screenshot(canvas, Image.open(write_mode), x=452, y=130, width=754)

    # Parent-brand block replaces the generic footer on the final card.
    tracking(draw, (px(64), px(678)), "A PRODUCT OF", F_MICRO, TEXT_FAINT, 1.4)
    mimora = Image.open(MIMORA / "wordmark-dark.webp").convert("RGBA")
    mh = px(25)
    mw = round(mh * mimora.width / mimora.height)
    mimora = mimora.resize((mw, mh), Image.Resampling.LANCZOS)
    canvas.alpha_composite(mimora, (px(64), px(700)))
    draw = ImageDraw.Draw(canvas)
    tracking(draw, (px(64), px(735)), "MIMORA.DEV  ·  EDDORA.MIMORA.DEV", F_MICRO, TEXT_FAINT, 1.2)
    save(canvas, "07-offline-mimora.png")

    # --- Product Hunt logo / thumbnail (240x240 recommended) -------------
    ASSETS.mkdir(parents=True, exist_ok=True)
    thumb = master_icon.resize((240, 240), Image.Resampling.LANCZOS)
    thumb_path = ASSETS / "thumbnail-240.png"
    thumb.save(thumb_path, format="PNG", optimize=True)
    print(f"wrote {thumb_path.relative_to(ROOT)} ({thumb_path.stat().st_size / 1024:.0f} KB)")

    # Also keep a 512px copy for press/directories (same icon source).
    icon_512 = ASSETS / "thumbnail-512.png"
    master_icon.save(icon_512, format="PNG", optimize=True)
    print(f"wrote {icon_512.relative_to(ROOT)} ({icon_512.stat().st_size / 1024:.0f} KB)")


if __name__ == "__main__":
    main()
