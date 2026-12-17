pragma Singleton
import QtQuick

// Central design tokens for both themes. C++ helpers receive htmlPalette /
// editorPalette maps so that inline HTML and syntax colors stay in sync.
QtObject {
    id: root

    readonly property bool dark: App.dark
    readonly property bool rtl: App.directionMode === "rtl"
                                ? true
                                : (App.directionMode === "ltr" ? false : Doc.autoRtl)

    readonly property string proseFont: "Vazirmatn"
    readonly property string monoFont: "JetBrains Mono"

    readonly property var lightPalette: ({
        "window": "#EFEBE4",
        "chrome": "#F7F4EF",
        "surface": "#FFFFFF",
        "surfaceAlt": "#F1EDE6",
        "segmentSelected": "#FFFFFF",
        "hover": "#EAE4DA",
        "pressed": "#E1D9CD",
        "toolbarBg": "#FAF8F4",
        "editorBg": "#FFFDF9",
        "previewBg": "#FBF9F5",
        "border": "#E2DCD1",
        "borderStrong": "#CEC6B8",
        "text": "#27241F",
        "heading": "#211E1A",
        "textSecondary": "#6E685E",
        "textMuted": "#9A9387",
        "accent": "#C2583B",
        "accentHover": "#AB4A30",
        "accentSoft": "#F7E5DE",
        "accentBorder": "#EBC5B7",
        "onAccent": "#FFF9F5",
        "link": "#1E7972",
        "selection": "#F2D2C6",
        "selectionText": "#27241F",
        "codeBg": "#F5F2EC",
        "codeHeader": "#ECE7DE",
        "codeBorder": "#E3DCD0",
        "codeText": "#2C2925",
        "inlineCode": "#B5482C",
        "inlineCodeBg": "#F3E9DF",
        "quoteBg": "#F6F1E8",
        "quoteBorder": "#E7DCCB",
        "tableHeader": "#F3EFE7",
        "tableStripe": "#FAF8F4",
        "scrollbar": "#C6BEB1",
        "tooltipBg": "#2A2724",
        "tooltipText": "#FAF7F2",
        "toastBg": "#2A2724",
        "toastText": "#FAF7F2",
        "shadow": "#26000000",
        "overlay": "#66000000",
        "danger": "#D14B4B",
        "dangerSoft": "#FBE7E5",
        "hlKeyword": "#A63D67",
        "hlString": "#2F7D52",
        "hlNumber": "#B5651D",
        "hlComment": "#979084",
        "hlFunction": "#2A62A8",
        "hlTag": "#A63D67",
        "hlProperty": "#8A5A1F"
    })

    readonly property var darkPalette: ({
        "window": "#101012",
        "chrome": "#141416",
        "surface": "#1F1F23",
        "surfaceAlt": "#26262B",
        "segmentSelected": "#34343B",
        "hover": "#2A2A30",
        "pressed": "#323239",
        "toolbarBg": "#1A1A1D",
        "editorBg": "#18181B",
        "previewBg": "#151517",
        "border": "#2B2B32",
        "borderStrong": "#3E3E47",
        "text": "#F0ECE4",
        "heading": "#F8F3EB",
        "textSecondary": "#A9A49B",
        "textMuted": "#7A766F",
        "accent": "#EF8767",
        "accentHover": "#F59B80",
        "accentSoft": "#3B241D",
        "accentBorder": "#61372B",
        "onAccent": "#22110B",
        "link": "#62C7BD",
        "selection": "#4D3027",
        "selectionText": "#FFF7F0",
        "codeBg": "#121215",
        "codeHeader": "#1C1C20",
        "codeBorder": "#2B2B31",
        "codeText": "#E8E3DA",
        "inlineCode": "#F2A98A",
        "inlineCodeBg": "#30231E",
        "quoteBg": "#1C1A19",
        "quoteBorder": "#2E2926",
        "tableHeader": "#242226",
        "tableStripe": "#1B1B1E",
        "scrollbar": "#4A4A53",
        "tooltipBg": "#F0ECE4",
        "tooltipText": "#1E1D1B",
        "toastBg": "#F0ECE4",
        "toastText": "#1E1D1B",
        "shadow": "#7A000000",
        "overlay": "#99000000",
        "danger": "#F07272",
        "dangerSoft": "#3A1E1E",
        "hlKeyword": "#E88CA9",
        "hlString": "#9BD48A",
        "hlNumber": "#F0B36A",
        "hlComment": "#81808A",
        "hlFunction": "#8BB9F2",
        "hlTag": "#E88CA9",
        "hlProperty": "#F0C27A"
    })

    readonly property var p: dark ? darkPalette : lightPalette

    readonly property color window: p.window
    readonly property color chrome: p.chrome
    readonly property color surface: p.surface
    readonly property color surfaceAlt: p.surfaceAlt
    readonly property color segmentSelected: p.segmentSelected
    readonly property color hover: p.hover
    readonly property color pressed: p.pressed
    readonly property color toolbarBg: p.toolbarBg
    readonly property color editorBg: p.editorBg
    readonly property color previewBg: p.previewBg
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
    readonly property color onAccent: p.onAccent
    readonly property color link: p.link
    readonly property color selection: p.selection
    readonly property color selectionText: p.selectionText
    readonly property color codeBg: p.codeBg
    readonly property color codeHeader: p.codeHeader
    readonly property color codeBorder: p.codeBorder
    readonly property color codeText: p.codeText
    readonly property color inlineCode: p.inlineCode
    readonly property color inlineCodeBg: p.inlineCodeBg
    readonly property color quoteBg: p.quoteBg
    readonly property color quoteBorder: p.quoteBorder
    readonly property color tableHeader: p.tableHeader
    readonly property color tableStripe: p.tableStripe
    readonly property color scrollbar: p.scrollbar
    readonly property color tooltipBg: p.tooltipBg
    readonly property color tooltipText: p.tooltipText
    readonly property color toastBg: p.toastBg
    readonly property color toastText: p.toastText
    readonly property color shadow: p.shadow
    readonly property color overlay: p.overlay
    readonly property color danger: p.danger
    readonly property color dangerSoft: p.dangerSoft

    readonly property var htmlPalette: ({
        "text": p.text,
        "secondary": p.textSecondary,
        "accent": p.accent,
        "accentSoft": p.accentSoft,
        "link": p.link,
        "inlineCode": p.inlineCode,
        "inlineCodeBg": p.inlineCodeBg,
        "codeText": p.codeText,
        "monoFont": monoFont,
        "hlKeyword": p.hlKeyword,
        "hlString": p.hlString,
        "hlNumber": p.hlNumber,
        "hlComment": p.hlComment,
        "hlFunction": p.hlFunction,
        "hlTag": p.hlTag,
        "hlProperty": p.hlProperty
    })

    readonly property var editorPalette: ({
        "heading": p.heading,
        "marker": p.accent,
        "faint": p.textMuted,
        "link": p.link,
        "code": p.codeText,
        "inlineCode": p.inlineCode,
        "inlineCodeBg": p.inlineCodeBg,
        "quote": p.textSecondary
    })

    function alpha(color, a) {
        return Qt.rgba(color.r, color.g, color.b, a);
    }

    function isDarkColor(c) {
        return (c.r * 0.2126 + c.g * 0.7152 + c.b * 0.0722) < 0.45;
    }
}
