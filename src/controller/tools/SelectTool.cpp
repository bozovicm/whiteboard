#include "SelectTool.hpp"
#include "PageScene.hpp"
#include "DrawableItem.hpp"

void SelectTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    QGraphicsItem* item = scene->itemAt(event->scenePos(), QTransform());

    if (_selected) {
        _selected->setSelected(false);
        _selected = nullptr;
    }

    auto* drawable = dynamic_cast<DrawableItem*>(item);
    if (!drawable) return;

    _selected = drawable;
    _selected->setSelected(true);

    _lastPos = event->scenePos();
}

void SelectTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (!_selected) return;

    //test
    QPointF delta = event->scenePos() - _lastPos;
    _selected->moveBy(delta.x(), delta.y());
    _lastPos = event->scenePos();
}

void SelectTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    _selected = nullptr;
}
