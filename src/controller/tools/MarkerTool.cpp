#include "MarkerTool.hpp"
#include "MarkerItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "ToolManager.hpp"


void MarkerTool::onMousePress(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    _pendingOpId = QUuid::createUuid();
    auto manager = ToolManager::instance();
    _draft = std::make_unique<MarkerDraft>(manager->lineColor(), manager->lineThickness());
    _draft->update(event->scenePos());
    _item = new MarkerItem(_draft->elementId(), _draft->data());
    AddItemOperation* op = new AddItemOperation(_pendingOpId, scene->pageIdx(), _item);
    scene->addOperation(op);
}

void MarkerTool::onMouseMove(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    if (!_draft || !_item) return;
    _draft->update(event->scenePos());
    scene->getOperation(_pendingOpId)->update(_draft->elementId(), _draft->data());
}

void MarkerTool::onMouseRelease(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    if (!_draft) return;
    AddItemRequestModel requestModel(scene->pageIdx(), _draft->toElement());
    Request<AddItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().addElement(request);
    _draft.reset();
    _item = nullptr; // sad ga scena ownuje
}
