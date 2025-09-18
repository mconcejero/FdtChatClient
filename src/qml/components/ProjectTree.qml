import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// Placeholder: simple buttons for demo. Replace with a proper tree later.
Item {
    id: tree
    signal newThread()
    Column {
        spacing: 6
        Button { text: "+ Nuevo hilo"; onClicked: tree.newThread() }
    }
}