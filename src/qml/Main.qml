import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import FdtChatClient 1.0
import "components"
import "styles"

ApplicationWindow {
    id: win
    width: 1200
    height: 800
    visible: true
    title: "FDT Chat Client"

    // Initialize with a safe empty array; then update on signal
    property var msgs: []

    Theme { id: theme }

    SettingsDialog { id: settings }

    RowLayout {
        anchors.fill: parent
        Sidebar {
            Layout.preferredWidth: 280
            onOpenSettings: {
                settings.open()
            }
            onNewThread: {
                appController.startNewThread(1) // demo: project id 1 (Root)
            }
        }
        Rectangle { width: 1; color: theme.subtle }
        ChatView {
            id: chat
            Layout.fillWidth: true
            Layout.fillHeight: true
            messages: win.msgs
            onSendMessage: appController.sendMessage(text)
        }
    }

    footer: ToolBar {
        RowLayout {
            anchors.fill: parent
            spacing: 8
            Label { text: "Endpoint:"; color: theme.text; Layout.leftMargin: 12 }
            Text { text: appController.endpoint; color: theme.text }
            Label { text: " | Modelo:"; color: theme.text }
            Text { text: appController.model; color: theme.text }
        }
    }

    Connections {
        target: appController
        function onMessagesUpdated(){ win.msgs = appController.currentMessages() }
    }

    Component.onCompleted: {
        // On startup, msgs snapshot
        win.msgs = appController.currentMessages()
    }

    onClosing: {
        if (settings.visible) settings.close()
    }
}