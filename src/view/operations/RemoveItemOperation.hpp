#pragma once

#include "Operation.hpp"
#include "PageScene.hpp"
#include "DrawableFactory.hpp"

#include <QtTypes>

class DrawableItem;

class RemoveItemOperation: public Operation {
public:
    qint32 pageIdx;
    RemoveItemOperation(QUuid id, qint32 pageIdx)
        : Operation(id), pageIdx(pageIdx) {}
    QSet<DrawableItem*> _items;

    void update(const DrawableData& data) override {
        _items.insert(DrawableFactory::create(data));
    }
    void commit(PageScene* scene) override {}
    void rollback(PageScene* scene) override {
        for (auto item: _items) {
            scene->addItem(item);
        }
    }
};
