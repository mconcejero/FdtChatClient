import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: root
    property string role: "assistant" // default
    property string text: ""
    radius: 10
    color: role === "user" ? "#1f2937" : "#0b5c2e" // user dark gray, assistant greenish
    width: parent ? parent.width : 600

    ColumnLayout {
        anchors.fill: parent; anchors.margins: 10
        TextArea {
            readOnly: true
            text: (root.text !== undefined && root.text !== null) ? root.text : ""
            wrapMode: Text.Wrap
            color: "#e5e7eb"
            background: Rectangle { color: "transparent" }
        }
    }
}