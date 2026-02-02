#pragma once

#include "Operation.hpp"
#include "PageScene.hpp"
#include "DrawableFactory.hpp"

#include <QtTypes>

class DrawableItem;

class RemoveItemOperation: public Operation<PageScene> {
public:
    qint32 pageIdx;
    RemoveItemOperation(QUuid pendingOpId, qint32 pageIdx)
        : Operation(pendingOpId), pageIdx(pageIdx) {}
    DrawableItem* _item;

    void update(QUuid elementId, const DrawableData& data) override {
        _item = DrawableFactory::create(elementId, data);
    }
    void commit(PageScene* scene) override {}
    void rollback(PageScene* scene) override {
        scene->addItem(_item);
    }
};
