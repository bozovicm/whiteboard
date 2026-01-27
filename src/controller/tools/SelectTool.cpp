#include "SelectTool.hpp"
#include "PageScene.hpp"
#include "Controller.hpp"
#include "DrawableItem.hpp"
#include "Request.hpp"

void SelectTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    QGraphicsItem* item = scene->itemAt(event->scenePos(), QTransform());
    auto* drawable = dynamic_cast<DrawableItem*>(item);

    if(!item) {
        scene->clearSelection();
    }

    if (drawable) {
        scene->clearSelection();
        drawable->setSelected(!drawable->isSelected());
    }

    _selecting = true;

}

void SelectTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (!_selecting) return;


    QGraphicsItem* item = scene->itemAt(event->scenePos(), QTransform());
    auto* drawable = dynamic_cast<DrawableItem*>(item);


    if (drawable) {
        scene->clearSelection();
        drawable->setSelected(true);
    }


}

void SelectTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{

    _selecting = false;

}
