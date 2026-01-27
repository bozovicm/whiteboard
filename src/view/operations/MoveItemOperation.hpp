#ifndef MOVEITEMOPERATION_H
#define MOVEITEMOPERATION_H

#include "DrawableItem.hpp"
#include "Operation.hpp"

class MoveItemOperation : public Operation<PageScene> {
public:
    QUuid elementId;
    QPointF oldPos;
    QPointF newPos;
    DrawableItem* item;

    MoveItemOperation(
        QUuid opId,
        DrawableItem* item,
        QPointF oldPos,
        QPointF newPos
        )
        : Operation(opId),
        elementId(item->elementId()),
        oldPos(oldPos),
        newPos(newPos),
        item(item) {}


    void commit(PageScene* page) override {

        //item->setPos(oldPos);
        //item->setPos(QPointF(0, 0));
        /*
        QPointF delta = newPos - oldPos;
        DrawableData d = item->getData();
        std::visit([&](auto& data) {
            using T = std::decay_t<decltype(data)>;
            if constexpr (std::is_same_v<T, StrokeData>) {
                for (auto& p : data.points) p += delta;
            } else if constexpr (std::is_same_v<T, LineData>) {
                data.start += delta; data.end += delta;
                for (auto& p : data.points) p += delta;
            } else if constexpr (std::is_same_v<T, RectangleData>) {
                data.rect.translate(delta);
            } else if constexpr (std::is_same_v<T, ImageData>) {
                data.rect.translate(delta);
            }
        }, d);

        item->setPos(QPointF(0,0));
        item->sync(d);*/
    }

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
        //QPointF delta = newPos - oldPos;
        //DrawableData d = item->getData();



        //item->setPos(QPointF(0,0));
        //item->sync(newData);
    }
};

#endif // MOVEITEMOPERATION_H
