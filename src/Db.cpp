#include "Db.h"
#include <QStandardPaths>
#include <QDir>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

Db& Db::instance() {
    static Db inst;
    return inst;
}

bool Db::open() {
    const auto base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(base);
    const QString path = base + "/fdt_chatclient.sqlite";

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);
    if (!m_db.open()) {
        qWarning() << "DB open failed:" << m_db.lastError();
        return false;
    }
    QSqlQuery q(m_db);

    // Projects
    q.exec("CREATE TABLE IF NOT EXISTS projects("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "name TEXT NOT NULL,"
           "parent_id INTEGER NULL"
           ")");

    // Threads (chat conversations)
    q.exec("CREATE TABLE IF NOT EXISTS threads("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "project_id INTEGER,"
           "title TEXT,"
           "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
           ")");

    // Messages
    q.exec("CREATE TABLE IF NOT EXISTS messages("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "thread_id INTEGER,"
           "role TEXT,"
           "content TEXT,"
           "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
           ")");

    // Memory (per project) — vector-ready schema
    q.exec("CREATE TABLE IF NOT EXISTS memory("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "project_id INTEGER,"
           "type TEXT,"
           "text TEXT,"
           "embedding BLOB NULL,"
           "meta TEXT,"
           "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
           ")");

    // Files indexed for RAG
    q.exec("CREATE TABLE IF NOT EXISTS files("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "project_id INTEGER,"
           "path TEXT,"
           "status TEXT,"
           "meta TEXT"
           ")");

    // Ensure at least one root project exists
    if (q.exec("SELECT COUNT(*) FROM projects") && q.next()) {
        const int count = q.value(0).toInt();
        if (count == 0) {
            QSqlQuery ins(m_db);
            ins.prepare("INSERT INTO projects(name, parent_id) VALUES(?, NULL)");
            ins.addBindValue("Root");
            if(!ins.exec()) qWarning() << ins.lastError();
        }
    }

    return true;
}