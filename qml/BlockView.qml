import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Renders one parsed Markdown block. Block quotes reuse this component
// recursively for their children.
Item {
    id: root
    property var block: ({})
    property bool muted: false
    signal toggleCollapsed()

    readonly property string kind: block && block.type ? block.type : "paragraph"
    readonly property int level: block && block.level ? block.level : 1
    readonly property bool blockRtl: block && block.rtl === true
    readonly property bool collapsible: kind === "heading" && block && block.collapsible === true
    readonly property bool collapsed: kind === "heading" && block && block.collapsed === true
    readonly property real extraTop: kind === "heading"
                                        ? (level === 1 ? 16 : (level === 2 ? 10 : 4))
                                        : (kind === "hr" ? 2 : 0)
    readonly property real extraBottom: kind === "heading" ? 2 : (kind === "hr" ? 2 : 0)

    width: parent ? parent.width : 420
    implicitHeight: (loader.item ? loader.item.implicitHeight : 0) + extraTop + extraBottom
    height: implicitHeight
    LayoutMirroring.enabled: blockRtl
    LayoutMirroring.childrenInherit: true

    readonly property real bodySize: App.fontSize + 1
    readonly property color bodyColor: muted ? Theme.previewSecondary : Theme.previewText
    // PreviewPane mirrors the layout in RTL. Qt mirrors explicit text alignment
    // under LayoutMirroring, so AlignLeft becomes visually right-aligned in RTL
    // and stays left-aligned in LTR.
    readonly property int bodyAlign: Text.AlignLeft

    Loader {
        id: loader
        y: root.extraTop
        width: root.width
        sourceComponent: {
            switch (root.kind) {
            case "heading": return headingComponent;
            case "paragraph": return paragraphComponent;
            case "mermaid": return mermaidComponent;
            case "code": return codeComponent;
            case "quote": return quoteComponent;
            case "list": return listComponent;
            case "table": return tableComponent;
            case "hr": return hrComponent;
            case "image": return imageComponent;
            default: return paragraphComponent;
            }
        }
    }

    // -----------------------------------------------------------------------
    // Heading
    // -----------------------------------------------------------------------
    Component {
        id: headingComponent
        Column {
            id: headingColumn
            width: loader.width
            spacing: 7

            RowLayout {
                id: headingRow
                width: parent.width
                spacing: 6

                Item {
                    id: collapseButton
                    visible: root.collapsible
                    Layout.alignment: Qt.AlignTop
                    Layout.preferredWidth: 22
                    Layout.preferredHeight: 22
                    Layout.topMargin: Math.max(2, Math.round(headingText.font.pixelSize * 0.1))

                    Rectangle {
                        anchors.fill: parent
                        radius: 6
                        color: collapseMouse.containsMouse ? Theme.previewHover : "transparent"
                        Behavior on color { ColorAnimation { duration: 110 } }
                    }

                    Icon {
                        anchors.centerIn: parent
                        name: "chevron-down"
                        size: 15
                        color: collapseMouse.containsMouse ? Theme.previewGoldStrong
                                                           : Theme.previewSecondary
                        rotation: root.collapsed ? (root.blockRtl ? 90 : -90) : 0
                        Behavior on rotation { NumberAnimation { duration: 110 } }
                    }

                    MouseArea {
                        id: collapseMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.toggleCollapsed()
                    }

                    AppToolTip {
                        anchorItem: collapseButton
                        hovered: collapseMouse.containsMouse
                        text: root.collapsed ? "Expand section" : "Collapse section"
                        delay: 500
                    }
                }

                Text {
                    id: headingText
                    readonly property bool displayType: !root.blockRtl && root.level <= 3

                    Layout.fillWidth: true
                    text: root.block && root.block.html !== undefined ? root.block.html : ""
                    textFormat: Text.RichText
                    wrapMode: Text.Wrap
                    font.family: displayType ? Theme.displayFont : Theme.proseFont
                    font.pixelSize: root.level === 1 ? (displayType ? App.fontSize + 22 : App.fontSize + 15)
                                   : root.level === 2 ? (displayType ? App.fontSize + 14 : App.fontSize + 9)
                                   : root.level === 3 ? (displayType ? App.fontSize + 8 : App.fontSize + 5)
                                   : root.level === 4 ? App.fontSize + 3
                                   : root.level === 5 ? App.fontSize + 1
                                   : App.fontSize
                    font.weight: root.level <= 2 ? Font.Bold
                                 : root.level <= 4 ? Font.DemiBold : Font.Medium
                    font.letterSpacing: displayType ? 0.1 : 0
                    color: root.level <= 3 ? Theme.previewHeading : Theme.previewSecondary
                    lineHeight: displayType ? (root.level <= 2 ? 1.02 : 1.06)
                                            : (root.level <= 2 ? 1.08 : 1.12)
                    horizontalAlignment: root.bodyAlign
                    linkColor: Theme.previewLink
                    onLinkActivated: (link) => App.openUrl(link)

                    HoverHandler {
                        cursorShape: headingText.hoveredLink.length > 0 ? Qt.PointingHandCursor
                                                                        : Qt.ArrowCursor
                    }
                }
            }

            NordicRule {
                visible: root.level === 1
                x: root.blockRtl ? headingColumn.width - width : 0
                width: 96
                height: 10
            }
        }
    }

    // -----------------------------------------------------------------------
    // Paragraph
    // -----------------------------------------------------------------------
    Component {
        id: paragraphComponent
        Text {
            id: paragraphText
            width: loader.width
            text: root.block && root.block.html !== undefined ? root.block.html : ""
            textFormat: Text.RichText
            wrapMode: Text.Wrap
            font.family: Theme.proseFont
            font.pixelSize: root.bodySize
            color: root.bodyColor
            lineHeight: 1.12
            horizontalAlignment: root.bodyAlign
            linkColor: Theme.previewLink
            onLinkActivated: (link) => App.openUrl(link)

            HoverHandler {
                cursorShape: paragraphText.hoveredLink.length > 0 ? Qt.PointingHandCursor
                                                                  : Qt.ArrowCursor
            }
        }
    }

    // -----------------------------------------------------------------------
    // List
    // -----------------------------------------------------------------------
    Component {
        id: listComponent
        Column {
            id: listColumn
            width: loader.width
            spacing: 7

            Repeater {
                model: root.block && root.block.items ? root.block.items : []
                delegate: Item {
                    id: listRow
                    required property var modelData
                    readonly property int itemLevel: modelData.level || 0
                    readonly property bool itemRtl: modelData.rtl === true
                    readonly property bool isTask: modelData.task === true
                    readonly property bool isChecked: modelData.checked === true
                    readonly property real indent: itemLevel * 22

                    width: listColumn.width
                    height: itemText.implicitHeight
                    LayoutMirroring.enabled: itemRtl
                    LayoutMirroring.childrenInherit: true

                    Text {
                        id: markerText
                        visible: !listRow.isTask
                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.leftMargin: listRow.indent + 1
                        width: 26
                        text: listRow.modelData.marker || ""
                        font.family: Theme.proseFont
                        font.pixelSize: root.bodySize
                        font.weight: Font.DemiBold
                        color: Theme.previewGold
                        horizontalAlignment: Text.AlignLeft
                    }

                    Rectangle {
                        id: checkbox
                        visible: listRow.isTask
                        anchors.left: parent.left
                        anchors.leftMargin: listRow.indent + 4
                        anchors.top: parent.top
                        anchors.topMargin: 4
                        width: 17
                        height: 17
                        radius: 5
                        color: listRow.isChecked ? Theme.previewGold
                                                 : (checkboxMouse.containsMouse ? Theme.previewHover : "transparent")
                        border.width: 1.5
                        border.color: listRow.isChecked
                                      ? Theme.previewGold
                                      : (checkboxMouse.containsMouse ? Theme.previewGoldStrong
                                                                     : Theme.previewBorderStrong)

                        Icon {
                            anchors.centerIn: parent
                            visible: listRow.isChecked
                            name: "check"
                            size: 12
                            color: Theme.previewSurface
                        }

                        MouseArea {
                            id: checkboxMouse
                            anchors.centerIn: parent
                            width: Math.max(parent.width + 10, 26)
                            height: Math.max(parent.height + 10, 26)
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                const win = root.Window.window;
                                if (win && win.toggleTaskLine !== undefined)
                                    win.toggleTaskLine(listRow.modelData.line);
                            }
                        }
                    }

                    Text {
                        id: itemText
                        anchors.left: parent.left
                        anchors.leftMargin: listRow.indent + 32
                        anchors.right: parent.right
                        anchors.rightMargin: 0
                        text: listRow.modelData.html || ""
                        textFormat: Text.RichText
                        wrapMode: Text.Wrap
                        font.family: Theme.proseFont
                        font.pixelSize: root.bodySize
                        color: root.bodyColor
                        lineHeight: 1.1
                        horizontalAlignment: root.bodyAlign
                        linkColor: Theme.previewLink
                        onLinkActivated: (link) => App.openUrl(link)

                        HoverHandler {
                            cursorShape: itemText.hoveredLink.length > 0 ? Qt.PointingHandCursor
                                                                         : Qt.ArrowCursor
                        }
                    }
                }
            }
        }
    }

    // -----------------------------------------------------------------------
    // Block quote (recursive)
    // -----------------------------------------------------------------------
    Component {
        id: quoteComponent
        Rectangle {
            id: quoteBox
            width: loader.width
            implicitHeight: quoteColumn.implicitHeight + 28
            height: implicitHeight
            radius: 10
            color: Theme.previewQuoteBg
            border.width: 1
            border.color: Theme.previewQuoteBorder

            Rectangle {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.topMargin: 10
                anchors.bottomMargin: 10
                width: 3
                radius: 1.5
                color: Theme.previewGold
            }

            Column {
                id: quoteColumn
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.leftMargin: 22
                anchors.rightMargin: 18
                anchors.topMargin: 14
                anchors.bottomMargin: 14
                spacing: 8

                Repeater {
                    model: root.block && root.block.blocks ? root.block.blocks : []
                    // A Loader-based self reference is used instead of a static
                    // "BlockView { }" so QML allows recursive block quotes.
                    delegate: Loader {
                        width: quoteColumn.width
                        source: "BlockView.qml"
                        onLoaded: {
                            item.block = modelData;
                            item.muted = true;
                        }
                    }
                }
            }
        }
    }

    // -----------------------------------------------------------------------
    // Mermaid diagram
    // -----------------------------------------------------------------------
    Component {
        id: mermaidComponent
        MermaidBlock {
            block: root.block
        }
    }

    // -----------------------------------------------------------------------
    // Code block
    // -----------------------------------------------------------------------
    Component {
        id: codeComponent
        CodeBlock {
            block: root.block
        }
    }

    // -----------------------------------------------------------------------
    // Table
    // -----------------------------------------------------------------------
    Component {
        id: tableComponent
        TableBlock {
            block: root.block
        }
    }

    // -----------------------------------------------------------------------
    // Horizontal rule
    // -----------------------------------------------------------------------
    Component {
        id: hrComponent
        Rectangle {
            width: loader.width
            height: 1
            implicitHeight: 1
            color: Theme.previewBorder
        }
    }

    // -----------------------------------------------------------------------
    // Standalone image
    // -----------------------------------------------------------------------
    Component {
        id: imageComponent
        Item {
            id: imageWrapper
            width: loader.width
            implicitHeight: picture.status === Image.Ready ? picture.height : 0
            height: implicitHeight

            Image {
                id: picture
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(parent.width, 620, implicitWidth > 0 ? implicitWidth : 620)
                height: {
                    if (status !== Image.Ready || implicitWidth <= 0)
                        return 0;
                    return Math.min(460, implicitHeight * (width / implicitWidth));
                }
                source: root.block && root.block.url ? root.block.url : ""
                fillMode: Image.PreserveAspectFit
                asynchronous: true
                smooth: true
            }
        }
    }
}
