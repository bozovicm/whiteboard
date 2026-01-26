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
    //DrawableItem* original;
    //DrawableItem* modified;
    QUuid elementId;
    DrawableItem* item;
    DrawableData oldData;
    DrawableData newData;


    EditItemOperation(QUuid id, qint32 pageIdx, QUuid elementId,
                      DrawableData oldData, DrawableData newData, DrawableItem* item)
        : Operation(id), elementId(item->elementId()),
        oldData(std::move(oldData)), newData(std::move(newData)), item(item) {
    }

    void commit(PageScene* scene) override {
        item->setPos(QPointF(0, 0));
        std::visit([this](auto&& data) {
            using T = std::decay_t<decltype(data)>;

            if constexpr (std::is_same_v<T, StrokeData>) {
                if (auto* strokeItem = dynamic_cast<StrokeItem*>(item)) {
                    strokeItem->sync(data);
                }
            }
            else if constexpr (std::is_same_v<T, RectangleData>) {
                if (auto* rectItem = dynamic_cast<RectangleItem*>(item)) {
                    rectItem->sync(data);
                }
            }
            else if constexpr (std::is_same_v<T, LineData>) {
                if (auto* lineItem = dynamic_cast<LineItem*>(item)) {
                    lineItem->sync(data);
                }
            }
            else if constexpr (std::is_same_v<T, ImageData>) {
                if (auto* imageItem = dynamic_cast<ImageItem*>(item)) {
                    imageItem->sync(data);
                }
            }
        }, newData);
    }

    void rollback(PageScene* scene) override {
        item->setPos(QPointF(0, 0));
        std::visit([this](auto&& data) {
            using T = std::decay_t<decltype(data)>;

            if constexpr (std::is_same_v<T, StrokeData>) {
                if (auto* strokeItem = dynamic_cast<StrokeItem*>(item)) {
                    strokeItem->sync(data);
                }
            }
            else if constexpr (std::is_same_v<T, RectangleData>) {
                if (auto* rectItem = dynamic_cast<RectangleItem*>(item)) {
                    rectItem->sync(data);
                }
            }
            else if constexpr (std::is_same_v<T, LineData>) {
                if (auto* lineItem = dynamic_cast<LineItem*>(item)) {
                    lineItem->sync(data);
                }
            }else if constexpr (std::is_same_v<T, ImageData>) {
                if (auto* imageItem = dynamic_cast<ImageItem*>(item)) {
                    imageItem->sync(data);
                }
            }
        }, oldData);

    }

    void update(QUuid elementId, const DrawableData& data) override {}
};
