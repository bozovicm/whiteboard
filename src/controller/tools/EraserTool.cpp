#include "EraserTool.hpp"
#include "PageScene.hpp"
#include "DrawableItem.hpp"
#include "Controller.hpp"
#include "RemoveItemsRequestModel.hpp"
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
    _pendingOpId = QUuid::createUuid();
    RemoveItemOperation* op = new RemoveItemOperation(_pendingOpId, scene->pageIdx());
    scene->addOperation(op);

    DrawableItem* item = itemAt(scene, event->scenePos());
    if (!item) return;
    /* ovo je okej, zato sto sam item ovde brisemo; operacija cuva
     * set itema koje kasnije treba da nacrta ispocetka. problem koji treba resiti
     * je ocuvavanje id-jeva elemenata u tim itemima */
    scene->getOperation(_pendingOpId)->update(item->getData());
    scene->removeItem(item);
    _listIds.push_back(item->elementId);
}

void EraserTool::onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    qInfo() << "a";
    DrawableItem* item = itemAt(scene, event->scenePos());
    if (!item) return;
    /* ovo je okej, zato sto sam item ovde brisemo; operacija cuva
     * set itema koje kasnije treba da nacrta ispocetka. problem koji treba resiti
     * je ocuvavanje id-jeva elemenata u tim itemima */
    scene->getOperation(_pendingOpId)->update(item->getData());
    scene->removeItem(item);
    _listIds.push_back(item->elementId);
}

void EraserTool::onMouseRelease(QGraphicsSceneMouseEvent* /*event*/, PageScene* scene) {
    if (_listIds.empty())
        return;
    RemoveItemsRequestModel requestModel(scene->pageIdx(), _listIds);
    Request<RemoveItemsRequestModel> request(_pendingOpId, requestModel);
    scene->controller().removeElements(request);
}
