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
    _pendingOpId = QUuid::createUuid();
    RemoveItemOperation* op = new RemoveItemOperation(_pendingOpId, scene->pageIdx());
    scene->addOperation(op);

    /* okej je proslediti elementId i data; na osnovu toga, trenutno stanje
     * item-a ce biti rekonstruisano preko DrawableFactory u RemoveItemOperation.
     * to NECE biti ISTA INSTANCA, ali ce biti potpuno isti item po podacima.
     * to je okej, jer se ovaj item svejedno brise sa scene; ovo nam je potrebno
     * za rollback, kad se item-i iscrtavaju ispocetka i tad nam nije bitno da bude
     * ista instanca objekta. */
    scene->getOperation(_pendingOpId)->update(item->elementId(), item->getData());
    scene->removeItem(item);

    RemoveItemRequestModel requestModel(scene->pageIdx(), item->elementId());
    Request<RemoveItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().removeElement(request);
}

void EraserTool::onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    DrawableItem* item = itemAt(scene, event->scenePos());
    if (!item) return;
    _pendingOpId = QUuid::createUuid();
    RemoveItemOperation* op = new RemoveItemOperation(_pendingOpId, scene->pageIdx());
    scene->addOperation(op);

    /* okej je proslediti elementId i data; na osnovu toga, trenutno stanje
     * item-a ce biti rekonstruisano preko DrawableFactory u RemoveItemOperation.
     * to NECE biti ISTA INSTANCA, ali ce biti potpuno isti item po podacima.
     * to je okej, jer se ovaj item svejedno brise sa scene; ovo nam je potrebno
     * za rollback, kad se item-i iscrtavaju ispocetka i tad nam nije bitno da bude
     * ista instanca objekta. */
    scene->getOperation(_pendingOpId)->update(item->elementId(), item->getData());
    scene->removeItem(item);

    RemoveItemRequestModel requestModel(scene->pageIdx(), item->elementId());
    Request<RemoveItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().removeElement(request);
}

void EraserTool::onMouseRelease(QGraphicsSceneMouseEvent* /*event*/, PageScene* scene) {

}
