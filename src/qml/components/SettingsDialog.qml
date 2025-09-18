import QtQuick 2.15
import QtQuick.Controls 2.15

Dialog {
    id: dlg
    modal: true
    title: "Ajustes de conexión"
    property alias endpoint: endpointField.text
    property alias apiKey: keyField.text
    property alias model: modelField.text

    standardButtons: Dialog.Ok | Dialog.Cancel

    Column {
        spacing: 8
        padding: 12
        TextField { id: endpointField; placeholderText: "http://127.0.0.1:1234/v1" }
        TextField { id: keyField; placeholderText: "API Key (si aplica)"; echoMode: TextInput.Password }
        TextField { id: modelField; placeholderText: "Nombre del modelo en LM Studio" }
    }
}