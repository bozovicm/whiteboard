#include "StrokeTool.hpp"
#include "StrokeItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "ToolManager.hpp"
#include <QDebug>


void StrokeTool::onMousePress(QGraphicsSceneMouseEvent *event,PageScene *scene) {
    auto manager = ToolManager::instance();
    _draft = std::make_unique<StrokeDraft>(manager->lineColor(), manager->lineThickness()); // fixed
    _draft->update(event->scenePos());
    _item = new StrokeItem(_draft->elementId(), _draft->data());
    auto* op = scene->operationManager().create<AddItemOperation>(scene, scene->pageIdx(), _item);
    _pendingOpId = op->id;
}

void StrokeTool::onMouseMove(QGraphicsSceneMouseEvent *event,PageScene *scene) {
    if (!_draft || !_item) return;  // nije zapoceto crtanje
    _draft->update(event->scenePos()); // if ((dx * dx + dy * dy) < kvadrat)
    if (auto* op = scene->operationManager().get(_pendingOpId))
        op->update(_draft->elementId(), _draft->data());
}

void StrokeTool::onMouseRelease(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    if (!_draft) return;
    AddItemRequestModel requestModel(scene->pageIdx(), _draft->toElement());
    Request<AddItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().addElement(request);
    _draft.reset();
    _item = nullptr; // sad ga scena ownuje
}
