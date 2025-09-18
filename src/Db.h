#pragma once
#include <QSqlDatabase>

class Db {
public:
    static Db& instance();
    bool open();
    QSqlDatabase db() const { return m_db; }
private:
    Db() = default;
    QSqlDatabase m_db;
};