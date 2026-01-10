#include "EraserTool.hpp"
#include "PageScene.hpp"
#include "DrawableItem.hpp"
#include <QGraphicsItem>

DrawableItem* EraserTool::itemAt(PageScene* scene, const QPointF& pos) {
    const auto items = scene->items(pos);
    for (QGraphicsItem* item : items) {
        if (auto drawable = qgraphicsitem_cast<DrawableItem*>(item)) {
            return drawable;
        }
    }
    return nullptr;
}


void EraserTool::onMousePress(QGraphicsSceneMouseEvent* /*event*/,PageScene* /*scene*/) {
    _hoveredItems.clear();
}

void EraserTool::onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    DrawableItem* item = itemAt(scene, event->scenePos());
    if (!item) return;

    _hoveredItems.insert(item);
}



void EraserTool::onMouseRelease(QGraphicsSceneMouseEvent* /*event*/, PageScene* scene) {
    for (DrawableItem* item : _hoveredItems) {
        if (!item) continue;
        scene->removeItem(item);
        // delete item;             // oslobodi memoriju? , tool kao parent oslobadja?
    }
    _hoveredItems.clear();
}
