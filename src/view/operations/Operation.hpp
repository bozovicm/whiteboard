#pragma once

#include <QUuid>
#include "DrawableData.hpp"

class PageScene;

template <typename T>
class Operation {
public:
    QUuid id;
    Operation(QUuid id): id(id) {}
    virtual ~Operation() = default;
    virtual void commit(T* scene) = 0;
    virtual void rollback(T* scene) = 0;
    virtual void update(QUuid elementId, const DrawableData& data) = 0;
};
