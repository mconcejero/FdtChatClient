#pragma once
#include <QObject>

class MessageModel : public QObject {
    Q_OBJECT
public:
    explicit MessageModel(QObject* parent=nullptr) : QObject(parent) {}
};