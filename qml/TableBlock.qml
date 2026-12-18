import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// GFM pipe table. Column widths are proportional to content lengths computed
// by the parser; RowLayouts mirror automatically in RTL.
Rectangle {
    id: root
    property var block: ({})

    readonly property var headers: block && block.headers ? block.headers : []
    readonly property var rows: block && block.rows ? block.rows : []
    readonly property var aligns: block && block.aligns ? block.aligns : []
    readonly property var weights: block && block.weights ? block.weights : []
    readonly property int columns: headers.length
    readonly property bool blockRtl: block && block.rtl === true

    width: parent ? parent.width : 420
    implicitHeight: tableColumn.implicitHeight
    height: implicitHeight
    radius: 11
    color: Theme.previewSurface
    border.width: 1
    border.color: Theme.previewBorder
    clip: true

    function alignmentFor(col) {
        const a = (root.aligns[col] || "start");
        if (a === "center")
            return Text.AlignHCenter;
        if (a === "right")
            return Text.AlignRight;
        if (a === "left")
            return Text.AlignLeft;
        return root.blockRtl ? Text.AlignRight : Text.AlignLeft;
    }

    function columnWidth(col, fallbackCount) {
        const w = root.weights[col];
        const total = root.width;
        if (w !== undefined)
            return Math.max(1, total * w);
        return Math.max(1, total / Math.max(1, fallbackCount));
    }

    Column {
        id: tableColumn
        width: parent.width
        spacing: 0

        // Header row
        Rectangle {
            width: parent.width
            height: headerLayout.implicitHeight
            color: Theme.previewTableHeader

            RowLayout {
                id: headerLayout
                width: parent.width
                spacing: 0

                Repeater {
                    model: root.headers
                    delegate: Rectangle {
                        id: headerCell
                        required property var modelData
                        required property int index

                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.preferredWidth: root.columnWidth(index, root.headers.length)
                        Layout.minimumWidth: 0
                        color: "transparent"
                        implicitHeight: headerText.implicitHeight + 22

                        Text {
                            id: headerText
                            anchors.fill: parent
                            anchors.leftMargin: 14
                            anchors.rightMargin: 14
                            anchors.topMargin: 11
                            anchors.bottomMargin: 11
                            text: headerCell.modelData
                            textFormat: Text.RichText
                            wrapMode: Text.Wrap
                            font.family: Theme.proseFont
                            font.pixelSize: App.fontSize
                            font.weight: Font.DemiBold
                            color: Theme.previewHeading
                            lineHeight: 1.05
                            horizontalAlignment: root.alignmentFor(headerCell.index)
                            LayoutMirroring.enabled: false
                            linkColor: Theme.previewLink
                            onLinkActivated: (link) => App.openUrl(link)

                            HoverHandler {
                                cursorShape: headerText.hoveredLink.length > 0 ? Qt.PointingHandCursor
                                                                               : Qt.ArrowCursor
                            }
                        }
                    }
                }
            }
        }

        // Data rows
        Repeater {
            model: root.rows
            delegate: Rectangle {
                id: rowBackground
                required property var modelData
                required property int index
                readonly property var cells: modelData && modelData.cells ? modelData.cells : []

                width: tableColumn.width
                height: rowLayout.implicitHeight
                color: index % 2 === 0 ? Theme.previewSurface : Theme.previewTableStripe

                Rectangle {
                    anchors.top: parent.top
                    width: parent.width
                    height: 1
                    color: Theme.previewBorder
                }

                RowLayout {
                    id: rowLayout
                    width: parent.width
                    spacing: 0

                    Repeater {
                        model: rowBackground.cells
                        delegate: Rectangle {
                            id: dataCell
                            required property var modelData
                            required property int index

                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            Layout.preferredWidth: root.columnWidth(index, rowBackground.cells.length)
                            Layout.minimumWidth: 0
                            color: "transparent"
                            implicitHeight: dataText.implicitHeight + 22

                            Text {
                                id: dataText
                                anchors.fill: parent
                                anchors.leftMargin: 14
                                anchors.rightMargin: 14
                                anchors.topMargin: 11
                                anchors.bottomMargin: 11
                                text: dataCell.modelData
                                textFormat: Text.RichText
                                wrapMode: Text.Wrap
                                font.family: Theme.proseFont
                                font.pixelSize: App.fontSize
                                color: Theme.previewText
                                lineHeight: 1.05
                                horizontalAlignment: root.alignmentFor(dataCell.index)
                                LayoutMirroring.enabled: false
                                linkColor: Theme.previewLink
                                onLinkActivated: (link) => App.openUrl(link)

                                HoverHandler {
                                    cursorShape: dataText.hoveredLink.length > 0 ? Qt.PointingHandCursor
                                                                                 : Qt.ArrowCursor
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
