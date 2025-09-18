#pragma once
#include <QObject>

class ProjectModel : public QObject {
    Q_OBJECT
public:
    explicit ProjectModel(QObject* parent=nullptr) : QObject(parent) {}
};