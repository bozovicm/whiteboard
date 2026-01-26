#include "PageScene.hpp"
#include "Controller.hpp"
#include "DrawableItem.hpp"
#include "MoveItemOperation.hpp"
#include "MoveItemRequestModel.hpp"
#include "Request.hpp"
#include "MoveTool.hpp"

void MoveTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{


    _items.clear();
    _startPositions.clear();

    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            //qDebug() << drawable->elementId;
            _items.push_back(drawable);
            _startPositions[drawable] = drawable->pos();
        }
    }

    if (_items.isEmpty())
        return;

    _lastScenePos = event->scenePos();
    //_originalItemPos =

}

void MoveTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (_items.isEmpty())
        return;

    QPointF delta = event->scenePos() - _lastScenePos;

    for (auto* item : _items) {
        item->moveBy(delta.x(), delta.y());
        //item->setPos(event->scenePos());
    }

    _lastScenePos = event->scenePos();

}

void MoveTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{

    if (_items.isEmpty())
        return;
    for (auto* item : _items) {
        QPointF oldPos = _startPositions[item];
        QPointF newPos = item->pos();
        QPointF delta = newPos - oldPos;

        if (delta.isNull())
            continue;

        QUuid opId = QUuid::createUuid();

        //bice dodata MoveItemsOperation zbog undo-a
        auto* op = new MoveItemOperation(opId, item, oldPos, newPos);
        scene->addOperation(op);

        MoveItemRequestModel request(
            scene->pageIdx(),
            item->elementId(),
            delta
            );

        scene->controller().moveElement(
            Request<MoveItemRequestModel>(opId, request)
            );
    }

    _items.clear();
    _startPositions.clear();

}
