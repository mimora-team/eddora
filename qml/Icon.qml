import QtQuick
import QtQuick.Effects

// Monochrome Lucide icon, tinted with MultiEffect so a single SVG can follow
// the active theme and hover states.
Item {
    id: root
    property string name: ""
    property color color: Theme.textSecondary
    property real size: 18

    implicitWidth: size
    implicitHeight: size

    Image {
        id: sourceImage
        width: root.size
        height: root.size
        source: root.name.length > 0 ? "qrc:/icons/" + root.name + ".svg" : ""
        sourceSize.width: Math.ceil(root.size * 2)
        sourceSize.height: Math.ceil(root.size * 2)
        fillMode: Image.PreserveAspectFit
        smooth: true
        visible: false
    }

    MultiEffect {
        anchors.fill: sourceImage
        source: sourceImage
        colorization: 1.0
        colorizationColor: root.color
        autoPaddingEnabled: false
    }
}
