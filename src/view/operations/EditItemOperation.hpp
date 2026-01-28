#pragma once

#include "Operation.hpp"
#include "DrawableData.hpp"
#include "DrawableItem.hpp"
#include "LineItem.hpp"
#include "StrokeItem.hpp"
#include "RectangleItem.hpp"
#include "ImageItem.hpp"
#include <QDebug>

class EditItemOperation: public Operation<PageScene> {
public:
    qint32 pageIdx;
    QUuid elementId;
    DrawableItem* item;
    DrawableData oldData;
    DrawableData newData;

    EditItemOperation(QUuid pendingOpId,
                      qint32 pageIdx,
                      DrawableData oldData,
                      DrawableData newData,
                      DrawableItem* item)
        : Operation(pendingOpId), pageIdx(pageIdx), elementId(item->elementId()),
          oldData(std::move(oldData)), newData(std::move(newData)), item(item) {}

    void commit(PageScene* scene) override {}

    void rollback(PageScene* scene) override {
        item->sync(oldData);
    }

    void update(QUuid elementId, const DrawableData& data) override {
        newData = data;
        item->sync(newData);
    }
};
