#ifndef MOVEITEMOPERATION_H
#define MOVEITEMOPERATION_H

#include "DrawableItem.hpp"
#include "Operation.hpp"

class MoveItemOperation : public Operation {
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
        elementId(item->elementId),
        oldPos(oldPos),
        newPos(newPos),
        item(item) {}

    void commit(PageScene* page) override {
        item->setPos(newPos);
    }

    void rollback(PageScene* page) override {
        item->setPos(oldPos);
    }

    //bice potencijalno dodato
    void update(const DrawableData& data) override {}
};

#endif // MOVEITEMOPERATION_H
