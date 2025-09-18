#pragma once
#include <QObject>
#include <QVariantList>
#include "LmClient.h"

class AppController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString model READ model WRITE setModel NOTIFY modelChanged)
    Q_PROPERTY(QString endpoint READ endpoint WRITE setEndpoint NOTIFY endpointChanged)
    Q_PROPERTY(QString apiKey READ apiKey WRITE setApiKey NOTIFY apiKeyChanged)
public:
    explicit AppController(QObject* parent=nullptr);

    QString model() const { return m_model; }
    QString endpoint() const { return m_lm.endpoint(); }
    QString apiKey() const { return m_lm.apiKey(); }

    Q_INVOKABLE void sendMessage(const QString& userText);
    Q_INVOKABLE void startNewThread(int projectId);
    Q_INVOKABLE QVariantList currentMessages() const { return m_currentMessages; }
    Q_INVOKABLE void setCurrentThread(int threadId);

    Q_INVOKABLE void saveSettings(const QString& endpoint, const QString& apiKey, const QString& model);

public slots:
    void setModel(const QString& m);
    void setEndpoint(const QString& e);
    void setApiKey(const QString& k);

signals:
    void modelChanged();
    void endpointChanged();
    void apiKeyChanged();
    void messagesUpdated();

private slots:
    void onNetworkEvent();

private:
    void persistMessage(int threadId, const QString& role, const QString& content);
    void loadThreadMessages(int threadId);

    LmClient m_lm;
    QString m_model {"gpt-4o-mini"}; // placeholder; set to LM Studio model id
    int m_currentProjectId {-1};
    int m_currentThreadId {-1};
    QVariantList m_currentMessages; // list of {role, content}
};