#pragma once

#include "Operation.hpp"
#include "PageScene.hpp"

#include <QtTypes>

class DrawableItem;

class AddItemOperation: public Operation<PageScene> {
public:
    qint32 pageIdx;
    AddItemOperation(QUuid pendingOpId, qint32 pageIdx, DrawableItem* item)
        : Operation(pendingOpId), pageIdx(pageIdx), item(item) {}
    DrawableItem* item;

    void update(QUuid elementId, const DrawableData& data) override {
        Q_UNUSED(elementId);
        item->sync(data);
    }

    void commit(PageScene* scene) override {
        scene->addItem(item);
    }
    void rollback(PageScene* scene) override {
        scene->removeItem(item);
        delete item;
    }
};
