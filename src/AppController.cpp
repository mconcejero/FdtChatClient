#include "AppController.h"
#include "Db.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QDebug>

AppController::AppController(QObject* parent): QObject(parent) {
    // defaults (edit in settings dialog)
    m_lm.setEndpoint("http://127.0.0.1:1234/v1");
    m_lm.setApiKey("");
}

void AppController::saveSettings(const QString& endpoint, const QString& apiKey, const QString& model){
    m_lm.setEndpoint(endpoint);
    m_lm.setApiKey(apiKey);
    m_model = model; emit modelChanged(); emit endpointChanged(); emit apiKeyChanged();
}

// setters to satisfy Q_PROPERTY
void AppController::setModel(const QString& m){ if(m_model==m) return; m_model=m; emit modelChanged(); }
void AppController::setEndpoint(const QString& e){ if(endpoint()==e) return; m_lm.setEndpoint(e); emit endpointChanged(); }
void AppController::setApiKey(const QString& k){ if(apiKey()==k) return; m_lm.setApiKey(k); emit apiKeyChanged(); }

void AppController::startNewThread(int projectId){
    m_currentProjectId = projectId;
    QSqlQuery q(Db::instance().db());
    q.prepare("INSERT INTO threads(project_id, title) VALUES(?, ?)");
    q.addBindValue(projectId);
    q.addBindValue("Nuevo hilo");
    if(!q.exec()) qWarning() << q.lastError();
    m_currentThreadId = q.lastInsertId().toInt();
    m_currentMessages.clear(); emit messagesUpdated();
}

void AppController::setCurrentThread(int threadId){
    m_currentThreadId = threadId;
    loadThreadMessages(threadId);
}

void AppController::persistMessage(int threadId, const QString& role, const QString& content){
    QSqlQuery q(Db::instance().db());
    q.prepare("INSERT INTO messages(thread_id, role, content) VALUES(?,?,?)");
    q.addBindValue(threadId);
    q.addBindValue(role);
    q.addBindValue(content);
    if(!q.exec()) qWarning() << q.lastError();
}

void AppController::loadThreadMessages(int threadId){
    m_currentMessages.clear();
    QSqlQuery q(Db::instance().db());
    q.prepare("SELECT role, content FROM messages WHERE thread_id=? ORDER BY id ASC");
    q.addBindValue(threadId);
    if(q.exec()){
        while(q.next()){
            QVariantMap m; m["role"]=q.value(0).toString(); m["content"]=q.value(1).toString();
            m_currentMessages.append(m);
        }
    }
    emit messagesUpdated();
}

void AppController::sendMessage(const QString& userText){
    if(m_currentThreadId<0) return;

    // add user msg
    persistMessage(m_currentThreadId, "user", userText);
    QVariantMap um; um["role"]="user"; um["content"]=userText; m_currentMessages.append(um); emit messagesUpdated();

    // build history
    QList<ChatMessage> hist;
    for(const auto& v: m_currentMessages){
        auto m=v.toMap();
        hist.push_back({m["role"].toString(), m["content"].toString()});
    }

    // call LM Studio (streaming)
    m_lm.sendChat(m_model, hist, true, this, SLOT(onNetworkEvent()));
}

void AppController::onNetworkEvent(){
    auto* reply = qobject_cast<QNetworkReply*>(sender());
    if(!reply) return;

    if(reply->isFinished()){
        // finalize if needed
        return;
    }

    // Streaming lines in SSE-like format: "data: {json}\n\n"
    const QByteArray chunk = reply->readAll();
    const QList<QByteArray> lines = chunk.split('\n');
    static QString acc;
    for(const auto& raw: lines){
        const auto line = QString::fromUtf8(raw).trimmed();
        if(line.startsWith("data:")){
            const auto jsonStr = line.mid(5).trimmed();
            if(jsonStr=="[DONE]"){
                // persist the assistant msg (acc)
                if(!acc.isEmpty()){
                    persistMessage(m_currentThreadId, "assistant", acc);
                    QVariantMap am; am["role"]="assistant"; am["content"]=acc; m_currentMessages.append(am); emit messagesUpdated();
                    acc.clear();
                }
                continue;
            }
            const auto doc = QJsonDocument::fromJson(jsonStr.toUtf8());
            if(doc.isObject()){
                const auto obj = doc.object();
                const auto choices = obj.value("choices").toArray();
                if(!choices.isEmpty()){
                    const auto delta = choices.at(0).toObject().value("delta").toObject();
                    const auto content = delta.value("content").toString();
                    if(!content.isEmpty()){
                        acc += content;
                        // live update last assistant message in UI
                        if(!m_currentMessages.isEmpty() && m_currentMessages.last().toMap().value("role")=="assistant"){
                            auto last = m_currentMessages.last().toMap();
                            last["content"] = acc;
                            m_currentMessages.last() = last;
                        } else {
                            QVariantMap am; am["role"]="assistant"; am["content"]=acc; m_currentMessages.append(am);
                        }
                        emit messagesUpdated();
                    }
                }
            }
        }
    }
}