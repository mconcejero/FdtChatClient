import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: sidebar
    width: 260
    property alias onNewThread: projectTree.newThread
    signal openSettings()

    Rectangle { anchors.fill: parent; color: "#111827" }

    ColumnLayout {
        anchors.fill: parent
        padding: 10
        spacing: 8
        Label { text: "Proyectos"; color: "#e5e7eb"; font.bold: true }
        ProjectTree { id: projectTree }
        Button { text: "Ajustes"; onClicked: sidebar.openSettings(); }
    }
}