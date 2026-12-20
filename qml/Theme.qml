pragma Singleton
import QtQuick

// Central design tokens for the Eddora Nordic identity.
//
// The interface follows Nordic Blue / Ivory Cream / Rune Gold. Previews are
// always rendered on an ivory "paper" sheet, while the editor and chrome react
// to the dark / light toggle. Code blocks use a deep Nordic navy in both themes.
QtObject {
    id: root

    readonly property bool dark: App.dark
    readonly property bool editorRtl: App.editorDirectionMode === "rtl"
                                      ? true
                                      : (App.editorDirectionMode === "ltr" ? false : Doc.autoRtl)
    // The preview always follows the document's automatically detected direction.
    readonly property bool previewRtl: Doc.autoRtl

    // Brand constants from docs/Eddora Nordic App Branding Board.png
    readonly property color nordicBlue: "#0B2D4B"
    readonly property color fjordBlue: "#4A7CA6"
    readonly property color ivoryCream: "#F7F6F1"
    readonly property color stoneGray: "#6B7280"
    readonly property color runeGold: "#D4AF37"

    readonly property string proseFont: "Vazirmatn"
    readonly property string displayFont: "Cormorant Garamond"
    readonly property string monoFont: "JetBrains Mono"

    // The ivory preview sheet is intentionally light in both themes, echoing
    // the paper preview of the Eddora branding board.
    readonly property var paperPalette: ({
        "previewBg": "#F7F6F1",
        "previewSurface": "#FFFDF9",
        "previewText": "#0B2239",
        "previewHeading": "#0B2D4B",
        "previewSecondary": "#536273",
        "previewMuted": "#7B8693",
        "previewBorder": "#DDD8CB",
        "previewBorderStrong": "#C6BEAD",
        "previewAccent": "#A47B1F",
        "previewGold": "#B18A24",
        "previewGoldStrong": "#8F6C16",
        "previewGoldSoft": "#F3E8C8",
        "previewGoldBorder": "#E3D3A4",
        "previewLink": "#16466B",
        "previewInlineCode": "#0B2D4B",
        "previewInlineCodeBg": "#E4EBF1",
        "previewQuoteBg": "#EFECE3",
        "previewQuoteBorder": "#DDD6C6",
        "previewTableHeader": "#ECE8DD",
        "previewTableStripe": "#F3F1E8",
        "previewScrollbar": "#BDB5A4",
        "previewHover": "#ECE8DD"
    })

    // Code blocks and their highlighting are dark Nordic navy in both themes.
    readonly property var codePalette: ({
        "codeBg": "#071C2F",
        "codeHeader": "#051625",
        "codeBorder": "#1B3A53",
        "codeText": "#F3F0E7",
        "codeMuted": "#8FA7BA",
        "codeHover": "#133450",
        "codeGold": "#D4AF37",
        "codeScrollbar": "#2A506C",
        "hlKeyword": "#E2C05A",
        "hlString": "#9BCFB9",
        "hlNumber": "#E9AE74",
        "hlComment": "#7F97AB",
        "hlFunction": "#86BEE9",
        "hlTag": "#E2C05A",
        "hlProperty": "#C9D8E6"
    })

    readonly property var lightPalette: ({
        "window": "#ECE9DF",
        "chrome": "#F7F6F1",
        "surface": "#FFFDF8",
        "surfaceAlt": "#EFECE4",
        "segmentSelected": "#FFFDF9",
        "hover": "#E9E5DA",
        "pressed": "#DDD8CA",
        "toolbarBg": "#FBFAF6",
        "editorBg": "#FFFDF8",
        "border": "#DDD8CB",
        "borderStrong": "#C5BEAD",
        "text": "#0B2239",
        "heading": "#0B2D4B",
        "textSecondary": "#536273",
        "textMuted": "#7C8794",
        "accent": "#0B2D4B",
        "accentHover": "#123E63",
        "accentSoft": "#E5EDF3",
        "accentBorder": "#C3D3E0",
        "toggleBg": "#E5EDF3",
        "toggleBorder": "#C3D3E0",
        "toggleFg": "#0B2D4B",
        "onAccent": "#F7F6F1",
        "link": "#245F89",
        "selection": "#CFE0EE",
        "selectionText": "#0B2239",
        "editorCode": "#163B5C",
        "inlineCode": "#0B2D4B",
        "inlineCodeBg": "#E4EBF1",
        "scrollbar": "#B9B2A2",
        "tooltipBg": "#0B2239",
        "tooltipText": "#F7F6F1",
        "toastBg": "#0B2239",
        "toastText": "#F7F6F1",
        "shadow": "#260B2239",
        "overlay": "#660B2239",
        "danger": "#B4443F",
        "dangerSoft": "#F7E5E2",
        "gold": "#9C771F",
        "goldHover": "#836317",
        "goldSoft": "#F3E8C8",
        "goldBorder": "#E3D3A4"
    })

    readonly property var darkPalette: ({
        "window": "#061826",
        "chrome": "#0A2135",
        "surface": "#0F2B42",
        "surfaceAlt": "#15354F",
        "segmentSelected": "#1E4664",
        "hover": "#183D59",
        "pressed": "#21506F",
        "toolbarBg": "#0B253B",
        "editorBg": "#0C263C",
        "border": "#1C3E58",
        "borderStrong": "#2F5878",
        "text": "#F2EFE6",
        "heading": "#FAF7EE",
        "textSecondary": "#B2C4D3",
        "textMuted": "#819BAF",
        "accent": "#D9B650",
        "accentHover": "#E8C969",
        "accentSoft": "#332E1C",
        "accentBorder": "#5E4F25",
        "toggleBg": "#1E4664",
        "toggleBorder": "#3F6D8E",
        "toggleFg": "#E8C969",
        "onAccent": "#0A2033",
        "link": "#80B9E2",
        "selection": "#244C6A",
        "selectionText": "#FAF7EE",
        "editorCode": "#D8E4EE",
        "inlineCode": "#EACB6B",
        "inlineCodeBg": "#163650",
        "scrollbar": "#456884",
        "tooltipBg": "#F2EFE6",
        "tooltipText": "#0A2033",
        "toastBg": "#F2EFE6",
        "toastText": "#0A2033",
        "shadow": "#99040F19",
        "overlay": "#A6040F19",
        "danger": "#F08A85",
        "dangerSoft": "#3A2224",
        "gold": "#E2C15B",
        "goldHover": "#EFD274",
        "goldSoft": "#332F1C",
        "goldBorder": "#5E4F25"
    })

    readonly property var p: dark ? darkPalette : lightPalette
    readonly property var paper: paperPalette
    readonly property var code: codePalette

    // Interface chrome and editor
    readonly property color window: p.window
    readonly property color chrome: p.chrome
    readonly property color surface: p.surface
    readonly property color surfaceAlt: p.surfaceAlt
    readonly property color segmentSelected: p.segmentSelected
    readonly property color hover: p.hover
    readonly property color pressed: p.pressed
    readonly property color toolbarBg: p.toolbarBg
    readonly property color editorBg: p.editorBg
    readonly property color border: p.border
    readonly property color borderStrong: p.borderStrong
    readonly property color text: p.text
    readonly property color heading: p.heading
    readonly property color textSecondary: p.textSecondary
    readonly property color textMuted: p.textMuted
    readonly property color accent: p.accent
    readonly property color accentHover: p.accentHover
    readonly property color accentSoft: p.accentSoft
    readonly property color accentBorder: p.accentBorder
    readonly property color toggleBg: p.toggleBg
    readonly property color toggleBorder: p.toggleBorder
    readonly property color toggleFg: p.toggleFg
    readonly property color onAccent: p.onAccent
    readonly property color link: p.link
    readonly property color selection: p.selection
    readonly property color selectionText: p.selectionText
    readonly property color scrollbar: p.scrollbar
    readonly property color tooltipBg: p.tooltipBg
    readonly property color tooltipText: p.tooltipText
    readonly property color toastBg: p.toastBg
    readonly property color toastText: p.toastText
    readonly property color shadow: p.shadow
    readonly property color overlay: p.overlay
    readonly property color danger: p.danger
    readonly property color dangerSoft: p.dangerSoft
    readonly property color gold: p.gold
    readonly property color goldHover: p.goldHover
    readonly property color goldSoft: p.goldSoft
    readonly property color goldBorder: p.goldBorder

    // Preview paper (ivory in both themes)
    readonly property color previewBg: paper.previewBg
    readonly property color previewSurface: paper.previewSurface
    readonly property color previewText: paper.previewText
    readonly property color previewHeading: paper.previewHeading
    readonly property color previewSecondary: paper.previewSecondary
    readonly property color previewMuted: paper.previewMuted
    readonly property color previewBorder: paper.previewBorder
    readonly property color previewBorderStrong: paper.previewBorderStrong
    readonly property color previewAccent: paper.previewAccent
    readonly property color previewGold: paper.previewGold
    readonly property color previewGoldStrong: paper.previewGoldStrong
    readonly property color previewGoldSoft: paper.previewGoldSoft
    readonly property color previewGoldBorder: paper.previewGoldBorder
    readonly property color previewLink: paper.previewLink
    readonly property color previewInlineCode: paper.previewInlineCode
    readonly property color previewInlineCodeBg: paper.previewInlineCodeBg
    readonly property color previewQuoteBg: paper.previewQuoteBg
    readonly property color previewQuoteBorder: paper.previewQuoteBorder
    readonly property color previewTableHeader: paper.previewTableHeader
    readonly property color previewTableStripe: paper.previewTableStripe
    readonly property color previewScrollbar: paper.previewScrollbar
    readonly property color previewHover: paper.previewHover

    // Code blocks (dark Nordic navy in both themes)
    readonly property color codeBg: code.codeBg
    readonly property color codeHeader: code.codeHeader
    readonly property color codeBorder: code.codeBorder
    readonly property color codeText: code.codeText
    readonly property color codeMuted: code.codeMuted
    readonly property color codeHover: code.codeHover
    readonly property color codeGold: code.codeGold
    readonly property color codeScrollbar: code.codeScrollbar

    readonly property var htmlPalette: ({
        "text": paper.previewText,
        "secondary": paper.previewSecondary,
        "accent": paper.previewAccent,
        "accentSoft": paper.previewGoldSoft,
        "link": paper.previewLink,
        "inlineCode": paper.previewInlineCode,
        "inlineCodeBg": paper.previewInlineCodeBg,
        "codeText": code.codeText,
        "monoFont": monoFont,
        "hlKeyword": code.hlKeyword,
        "hlString": code.hlString,
        "hlNumber": code.hlNumber,
        "hlComment": code.hlComment,
        "hlFunction": code.hlFunction,
        "hlTag": code.hlTag,
        "hlProperty": code.hlProperty,
        "mermaidBg": paper.previewSurface,
        "mermaidFg": paper.previewText,
        "mermaidLine": "#7C8B98",
        "mermaidAccent": paper.previewGold,
        "mermaidMuted": paper.previewSecondary,
        "mermaidSurface": "#F4F1E8",
        "mermaidBorder": paper.previewBorderStrong,
        "mermaidFont": proseFont
    })

    readonly property var editorPalette: ({
        "heading": p.heading,
        "marker": p.gold,
        "faint": p.textMuted,
        "link": p.link,
        "code": p.editorCode,
        "inlineCode": p.inlineCode,
        "inlineCodeBg": p.inlineCodeBg,
        "quote": p.textSecondary,
        "codeBlockBg": code.codeBg,
        "codeBlockHeader": code.codeHeader,
        "codeBlockText": code.codeText,
        "codeBlockMuted": code.codeMuted,
        "codeBlockGold": code.codeGold,
        "danger": p.danger
    })

    function alpha(color, a) {
        return Qt.rgba(color.r, color.g, color.b, a);
    }

    function isDarkColor(c) {
        return (c.r * 0.2126 + c.g * 0.7152 + c.b * 0.0722) < 0.45;
    }
}
