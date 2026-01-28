#include "MarkerTool.hpp"
#include "MarkerItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "ToolManager.hpp"


void MarkerTool::onMousePress(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    auto manager = ToolManager::instance();
    _draft = std::make_unique<MarkerDraft>(manager->lineColor(), manager->lineThickness());
    _draft->update(event->scenePos());
    _item = new MarkerItem(_draft->elementId(), _draft->data());

    auto* op = scene->operationManager().create<AddItemOperation>(scene, scene->pageIdx(), _item);
    _pendingOpId = op->id;
}

void MarkerTool::onMouseMove(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    if (!_draft || !_item) return;
    _draft->update(event->scenePos());

    if (auto* op = scene->operationManager().get(_pendingOpId))
        op->update(_draft->elementId(), _draft->data());
}

void MarkerTool::onMouseRelease(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    if (!_draft) return;
    AddItemRequestModel requestModel(scene->pageIdx(), _draft->toElement());
    Request<AddItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().addElement(request);
    _draft.reset();
    _item = nullptr; // sad ga scena ownuje
}
