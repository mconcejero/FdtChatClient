import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "./"

Item {
    id: chat
    property var messages: []
    signal sendMessage(string text)

    ColumnLayout {
        anchors.fill: parent
        spacing: 8

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            Column {
                id: content
                width: parent.width
                Repeater {
                    // Guard: if messages is null/undefined, use empty array
                    model: (chat.messages ? chat.messages : [])
                    delegate: MessageBubble {
                        width: content.width
                        role: (modelData && modelData.role) ? modelData.role : "assistant"
                        text: (modelData && modelData.content) ? modelData.content : ""
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            TextField {
                id: input
                Layout.fillWidth: true
                placeholderText: "Escribe tu mensaje…"
                onAccepted: { if(text.trim().length>0){ chat.sendMessage(text); text="" } }
            }
            Button {
                text: "Enviar"
                onClicked: { if(input.text.trim().length>0){ chat.sendMessage(input.text); input.text="" } }
            }
        }
    }
}