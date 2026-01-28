#include "EraserTool.hpp"
#include "PageScene.hpp"
#include "DrawableItem.hpp"
#include "Controller.hpp"
#include "RemoveItemRequestModel.hpp"
#include "RemoveItemOperation.hpp"
#include "Request.hpp"

DrawableItem* EraserTool::itemAt(PageScene* scene, const QPointF& pos) {
    const auto items = scene->items(pos);
    for (QGraphicsItem* item : items) {
        if (auto drawable = qgraphicsitem_cast<DrawableItem*>(item)) {
            return drawable;
        }
    }
    return nullptr;
}


void EraserTool::onMousePress(QGraphicsSceneMouseEvent* event,PageScene* scene) {
    DrawableItem* item = itemAt(scene, event->scenePos());
    if (!item) return;

    auto* op = scene->operationManager().create<RemoveItemOperation>(scene, scene->pageIdx());
    op->update(item->elementId(), item->getData());
    scene->removeItem(item);

    RemoveItemRequestModel requestModel(scene->pageIdx(), item->elementId());
    Request<RemoveItemRequestModel> request(op->id, requestModel);
    scene->controller().removeElement(request);
}

void EraserTool::onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    DrawableItem* item = itemAt(scene, event->scenePos());
    if (!item) return;

    auto* op = scene->operationManager().create<RemoveItemOperation>(scene, scene->pageIdx());
    op->update(item->elementId(), item->getData());
    scene->removeItem(item);

    RemoveItemRequestModel requestModel(scene->pageIdx(), item->elementId());
    Request<RemoveItemRequestModel> request(op->id, requestModel);
    scene->controller().removeElement(request);
}

void EraserTool::onMouseRelease(QGraphicsSceneMouseEvent* /*event*/, PageScene* scene) {

}
