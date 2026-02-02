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
    PageScene* scene) {
    _lastScenePos = event->scenePos();

    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
            _startPositions[drawable] = drawable->pos();

            DrawableDraft* draft = drawable->getDraft();
            DrawableData oldData = drawable->getData();
            QUuid itemId = drawable->elementId();
            _drafts[itemId] = draft;

            auto* op = scene->operationManager()
                .create<EditItemOperation>(scene, scene->pageIdx(),
                        oldData, oldData, drawable);
            _pendingOpId = op->id;
        }
    }
}

void MoveTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {
    if (_items.isEmpty())
        return;

    QPointF delta = event->scenePos() - _lastScenePos;

    for (auto* item : _items) {
        DrawableDraft* draft = _drafts[item->elementId()]; //item->getDraft();
        draft->move(delta);

        if (auto* op = scene->operationManager().get(_pendingOpId))
            op->update(item->elementId(), draft->toElement().data);
    }

    _lastScenePos = event->scenePos();
}

void MoveTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {
    if (_items.isEmpty())
        return;

    for (auto* item : _items) {
        QPointF delta = event->scenePos() - _lastScenePos;

        DrawableDraft* draft = _drafts[item->elementId()];
        draft->move(delta);

        DrawableElement newElement = draft->toElement();
        DrawableData newData = newElement.data;

        if (auto* op = scene->operationManager().get(_pendingOpId))
            op->update(item->elementId(), newData);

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
