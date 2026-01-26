#include "RectangleTool.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include <QGraphicsSceneMouseEvent>
#include "ToolManager.hpp"

void RectangleTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {

    _pendingOpId = QUuid::createUuid();
    _startPos = event->scenePos();

    _draft = std::make_unique<RectangleDraft>(_startPos);
    _item = new RectangleItem(_draft->elementId(), _draft->data());

    auto manager = ToolManager::instance();
    _draft->setStyle(manager->lineColor(), manager->lineThickness());

    scene->addOperation(
        new AddItemOperation(_pendingOpId, scene->pageIdx(), _item)
        );
}

void RectangleTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {

    if (!_draft || !_item) return;

    QRectF rect(_startPos, event->scenePos());
    rect = rect.normalized();

    _draft->updateRect(rect);

    auto op = scene->getOperation(_pendingOpId);
    if (op) {
        op->update(_draft->elementId(), _draft->data());
    }
}

void RectangleTool::onMouseRelease(
    QGraphicsSceneMouseEvent*,
    PageScene* scene) {

    if (!_draft) return;

    AddItemRequestModel request(
        scene->pageIdx(),
        _draft->toElement()
        );

    scene->controller().addElement(
        Request<AddItemRequestModel>(_pendingOpId, request)
        );

    _draft.reset();
    _item = nullptr;
}
