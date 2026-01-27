#include "PageScene.hpp"
#include "Controller.hpp"
#include "DrawableItem.hpp"
#include "MoveItemOperation.hpp"
#include "MoveItemRequestModel.hpp"
#include "Request.hpp"
#include "MoveTool.hpp"
#include "StrokeDraft.hpp"
#include "EditItemOperation.hpp"

void MoveTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{


    _lastScenePos = event->scenePos();


    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
            _startPositions[drawable] = drawable->pos();

            DrawableDraft* draft = drawable->getDraft();
            DrawableData oldData = drawable->getData();
            QUuid itemId = drawable->elementId();
            QUuid opId = QUuid::createUuid();
            _drafts[itemId] = draft;

            _pendingOpId = opId;

            auto* op = new EditItemOperation(opId, 0, itemId, oldData, oldData, drawable);
            scene->addOperation(op);
            //delete draft;

        }
    }


}

void MoveTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (_items.isEmpty())
        return;

    QPointF delta = event->scenePos() - _lastScenePos;

    for (auto* item : _items) {
        DrawableDraft* draft = _drafts[item->elementId()]; //item->getDraft();
        draft->move(delta);
        scene->getOperation(_pendingOpId)->update(item->elementId(), draft->toElement().data);
        //delete draft;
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

        QPointF delta = event->scenePos() - _lastScenePos;


        DrawableDraft* draft = _drafts[item->elementId()];
        draft->move(delta);

        DrawableElement newElement = draft->toElement();
        DrawableData newData = newElement.data;

        scene->getOperation(_pendingOpId)->update(item->elementId(), newData);



        EditItemRequestModel request(
            scene->pageIdx(),
            item->elementId(),
            newElement);


        scene->controller().editElement(
            Request<EditItemRequestModel>(_pendingOpId, request)
            );

    }

    _drafts.clear();
    _items.clear();
    _startPositions.clear();

}
