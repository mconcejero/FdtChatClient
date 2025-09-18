#include "LmClient.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QBuffer>
#include <QNetworkReply>
#include <QDebug>

LmClient::LmClient(QObject* parent) : QObject(parent) {}

void LmClient::setEndpoint(const QString& e) {
    if (m_endpoint==e) return; m_endpoint=e; emit endpointChanged();
}
void LmClient::setApiKey(const QString& k) {
    if (m_apiKey==k) return; m_apiKey=k; emit apiKeyChanged();
}

void LmClient::sendChat(const QString& model,
                        const QList<ChatMessage>& history,
                        bool stream,
                        QObject* receiver,
                        const char* slot)
{
    // Build OpenAI-compatible payload
    QJsonArray msgs;
    for (const auto& m : history) {
        QJsonObject o; o["role"]=m.role; o["content"]=m.content; msgs.push_back(o);
    }
    QJsonObject body{
        {"model", model},
        {"messages", msgs},
        {"stream", stream}
    };

    QNetworkRequest req(QUrl(m_endpoint + "/chat/completions"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (!m_apiKey.isEmpty()) req.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    auto* reply = m_nam.post(req, QJsonDocument(body).toJson());

    if (!stream) {
        QObject::connect(reply, &QNetworkReply::finished, receiver, slot);
        return;
    }

    // Stream: deliver chunks as they arrive (SSE-like)
    QObject::connect(reply, &QIODevice::readyRead, receiver, slot);
    QObject::connect(reply, &QNetworkReply::finished, receiver, slot);
}