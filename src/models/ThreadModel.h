#pragma once
#include <QObject>

class ThreadModel : public QObject {
    Q_OBJECT
public:
    explicit ThreadModel(QObject* parent=nullptr) : QObject(parent) {}
};