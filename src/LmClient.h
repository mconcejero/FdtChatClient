#pragma once
#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonArray>

struct ChatMessage { QString role; QString content; };

class LmClient : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString endpoint READ endpoint WRITE setEndpoint NOTIFY endpointChanged)
    Q_PROPERTY(QString apiKey READ apiKey WRITE setApiKey NOTIFY apiKeyChanged)
public:
    explicit LmClient(QObject* parent=nullptr);
    QString endpoint() const { return m_endpoint; }
    QString apiKey() const { return m_apiKey; }

    Q_INVOKABLE void sendChat(const QString& model,
                              const QList<ChatMessage>& history,
                              bool stream,
                              QObject* receiver,
                              const char* slot);

public slots:
    void setEndpoint(const QString& e);
    void setApiKey(const QString& k);

signals:
    void endpointChanged();
    void apiKeyChanged();

private:
    QNetworkAccessManager m_nam;
    QString m_endpoint; // e.g. http://server:1234/v1
    QString m_apiKey;   // optional for LM Studio
};