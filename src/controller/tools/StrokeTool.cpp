#include "StrokeTool.hpp"
#include "StrokeItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "ToolManager.hpp"
#include <QDebug>


void StrokeTool::onMousePress(QGraphicsSceneMouseEvent *event,PageScene *scene) {
    _pendingOpId = QUuid::createUuid(); //svaki stoke svoj id
    auto manager = ToolManager::instance();
    _draft = std::make_unique<StrokeDraft>(manager->lineColor(), manager->lineThickness()); // fixed
    _draft->update(event->scenePos());
    _item = new StrokeItem(_draft->elementId(), _draft->data());
    AddItemOperation* op = new AddItemOperation(_pendingOpId, scene->pageIdx(), _item);
    scene->addOperation(op);
}

void StrokeTool::onMouseMove(QGraphicsSceneMouseEvent *event,PageScene *scene) {
    if (!_draft || !_item) return;  // nije zapoceto crtanje
    _draft->update(event->scenePos()); // if ((dx * dx + dy * dy) < kvadrat)
    scene->getOperation(_pendingOpId)->update(_draft->elementId(), _draft->data());
}

void StrokeTool::onMouseRelease(QGraphicsSceneMouseEvent *event, PageScene *scene) {
    if (!_draft) return;
    AddItemRequestModel requestModel(scene->pageIdx(), _draft->toElement());
    Request<AddItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().addElement(request);
    _draft.reset();
    _item = nullptr; // sad ga scena ownuje
}
