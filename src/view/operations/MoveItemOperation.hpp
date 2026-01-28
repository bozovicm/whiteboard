#ifndef MOVEITEMOPERATION_H
#define MOVEITEMOPERATION_H

#include "DrawableItem.hpp"
#include "Operation.hpp"

class MoveItemOperation : public Operation<PageScene> {
public:
    qint32 pageIdx;
    QUuid elementId;
    QPointF oldPos;
    QPointF newPos;
    DrawableItem* item;

    MoveItemOperation(QUuid pendingOpId, qint32 pageIdx, DrawableItem* item, QPointF oldPos, QPointF newPos)
        : Operation(pendingOpId), pageIdx(pageIdx),
          elementId(item->elementId()),
          oldPos(oldPos),
          newPos(newPos),
          item(item) {}


    void commit(PageScene* page) override {}

    void rollback(PageScene* page) override {
        QPointF delta = oldPos - newPos;

        DrawableData d = item->getData();

        std::visit([&](auto& data) {
            using T = std::decay_t<decltype(data)>;
            if constexpr (std::is_same_v<T, StrokeData>) {
                for (auto& p : data.points) p += delta;
            } else if constexpr (std::is_same_v<T, LineData>) {
                data.start += delta;
                data.end   += delta;
            } else if constexpr (std::is_same_v<T, RectangleData>) {
                data.rect.translate(delta);
            } else if constexpr (std::is_same_v<T, ImageData>) {
                data.rect.translate(delta);
            }
        }, d);

        item->setPos(QPointF(0,0));
        item->sync(d);

    }

    void update(QUuid elementId, const DrawableData& data) override {
        DrawableData newData = data;
    }
};

#endif // MOVEITEMOPERATION_H
