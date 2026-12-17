import QtQuick
import QtQuick.Controls

// Themed tooltip aligned to the centre of the hovered control. It opens below
// the target and flips above when there is not enough room near the bottom of
// the window.
ToolTip {
    id: root
    property Item anchorItem: null
    property bool hovered: false

    parent: anchorItem
    visible: hovered && text.length > 0
    delay: 500
    font.family: Theme.proseFont
    font.pixelSize: 12
    padding: 0

    x: anchorItem ? Math.round((anchorItem.width - width) / 2) : 0
    y: anchorItem ? (placeAbove ? -height - 8 : anchorItem.height + 8) : 0

    readonly property bool placeAbove: {
        if (!anchorItem)
            return false;
        const win = anchorItem.Window.window;
        if (!win)
            return false;
        const pt = anchorItem.mapToItem(win.contentItem, 0, anchorItem.height);
        return pt.y + height + 8 > win.height;
    }

    background: Rectangle {
        color: Theme.tooltipBg
        radius: 7
        implicitWidth: tipLabel.implicitWidth + 20
        implicitHeight: tipLabel.implicitHeight + 12
    }

    contentItem: Text {
        id: tipLabel
        text: root.text
        color: Theme.tooltipText
        font: root.font
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}
