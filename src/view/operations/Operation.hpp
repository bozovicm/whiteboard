#pragma once

#include <QUuid>
#include "DrawableData.hpp"

class PageScene;

class Operation {
public:
    QUuid id;
    Operation(QUuid id): id(id) {}
    virtual ~Operation() = default;
    virtual void commit(PageScene* scene) = 0;
    virtual void rollback(PageScene* scene) = 0;
    virtual void update(QUuid elementId, const DrawableData& data) = 0;
};
