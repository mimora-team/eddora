import QtQuick

// Monochrome Lucide icon. The SVG is tinted into a data URL by AppController
// and rendered as an image so it follows the active theme on every backend.
Item {
    id: root
    property string name: ""
    property color color: Theme.textSecondary
    property real size: 18

    implicitWidth: size
    implicitHeight: size

    Image {
        anchors.fill: parent
        source: root.name.length > 0 ? App.iconSource(root.name, root.color) : ""
        sourceSize.width: Math.ceil(root.size * 2)
        sourceSize.height: Math.ceil(root.size * 2)
        fillMode: Image.PreserveAspectFit
        smooth: true
        opacity: root.color.a
    }
}
