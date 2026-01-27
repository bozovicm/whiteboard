#include "PageScene.hpp"
#include "Controller.hpp"
#include "DrawableItem.hpp"
#include "EditItemOperation.hpp"
#include "ImageItem.hpp"
#include "MoveItemOperation.hpp"
#include "MoveItemRequestModel.hpp"
#include "Request.hpp"
#include "MoveTool.hpp"
#include "EditTool.hpp"
#include "EditItemRequestModel.hpp"
#include "Document.hpp"
#include "Page.hpp"

void EditTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    _items.clear();

    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
            _startTransforms[drawable] = drawable->transform();

            DrawableDraft* draft = drawable->getDraft();
            DrawableData oldData = drawable->getData();
            QUuid itemId = drawable->elementId();
            QUuid opId = QUuid::createUuid();
            _originalData[itemId] = oldData;

            _pendingOpId = opId;

            auto* op = new EditItemOperation(opId, 0, itemId, oldData, oldData, drawable);
            scene->addOperation(op);
        }
    }

    if (_items.isEmpty())
        return;

    _origBounds = selectionBounds(scene);
    _pressScenePos = event->scenePos();

    _activeHandle = hitTestHandle(_origBounds, _pressScenePos);
    if (_activeHandle == ResizeHandle::None)
        return;

    _resizing = true;
    _currentBounds = _origBounds;

}

void EditTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (!_resizing)
        return;

    QPointF delta = event->scenePos() - _pressScenePos;
    _currentBounds = _origBounds;

    switch (_activeHandle) {
    case ResizeHandle::TopLeft:
        _currentBounds.setTopLeft(_origBounds.topLeft() + delta);
        break;
    case ResizeHandle::TopRight:
        _currentBounds.setTopRight(_origBounds.topRight() + delta);
        break;
    case ResizeHandle::BottomLeft:
        _currentBounds.setBottomLeft(_origBounds.bottomLeft() + delta);
        break;
    case ResizeHandle::BottomRight:
        _currentBounds.setBottomRight(_origBounds.bottomRight() + delta);
        break;
    default:
        return;
    }

    QPointF pivot = _origBounds.center();
    QPointF mouse = event->scenePos();
    QTransform t = resizeTransform(_origBounds, _currentBounds, pivot, mouse);


    for (auto* item : _items)
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {

            DrawableDraft* draft = item->getDraft();
            DrawableData data = _originalData[item->elementId()];
            draft->map(_startTransforms[item] * t, data);
            scene->getOperation(_pendingOpId)->update(item->elementId(), draft->toElement().data);
        }

}

void EditTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (!_resizing)
        return;

    for (auto* item : _items) {

        QPointF pivot = _origBounds.center();
        QPointF mouse = event->scenePos();
        QTransform t = resizeTransform(_origBounds, _currentBounds, pivot, mouse);
        DrawableDraft* draft = item->getDraft();
        DrawableData data = _originalData[item->elementId()];
        draft->map(_startTransforms[item] * t, data);
        scene->getOperation(_pendingOpId)->update(item->elementId(), draft->toElement().data);

        EditItemRequestModel request(
            scene->pageIdx(),
            item->elementId(),
            draft->toElement().data);


        scene->controller().editElement(
            Request<EditItemRequestModel>(_pendingOpId, request)
            );
    }

    _items.clear();
    _resizing = false;
    _activeHandle = ResizeHandle::None;
}

QRectF EditTool::selectionBounds(PageScene* scene) const {
    QRectF bounds;
    for (QGraphicsItem* item : scene->selectedItems()) {
        bounds |= item->sceneBoundingRect();
    }
    return bounds;
}


void EditTool::changeColor(PageScene* scene) {


    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
        }
    }

    for (auto* drawable : _items) {
        DrawableDraft* draft = drawable->getDraft();
        DrawableElement element = draft->toElement();
        draft->setColor(_color);
        DrawableData newData = draft->toElement().data;

        QUuid editOpId = QUuid::createUuid();
        EditItemOperation* editOp = new EditItemOperation(
            editOpId,
            scene->pageIdx(),
            drawable->elementId(),
            element.data,  // old data
            newData,
            drawable
            );

        scene->addOperation(editOp);
        scene->getOperation(editOpId)->update(drawable->elementId(), draft->toElement().data);

        EditItemRequestModel editRequestModel(scene->pageIdx(), drawable->elementId(), newData);
        Request<EditItemRequestModel> editRequest(editOpId, editRequestModel);
        scene->controller().editElement(editRequest);
    }

}



void EditTool::changeWidth(PageScene* scene) {


    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
        }
    }

    for (auto* drawable : _items) {

        DrawableDraft* draft = drawable->getDraft();
        DrawableElement element = draft->toElement();
        draft->setThickness(_width);
        DrawableData newData = draft->toElement().data;
        QUuid editOpId = QUuid::createUuid();
        EditItemOperation* editOp = new EditItemOperation(
            editOpId,
            scene->pageIdx(),
            drawable->elementId(),
            element.data,  // old data
            newData,
            drawable
            );

        scene->addOperation(editOp);
        scene->getOperation(editOpId)->update(drawable->elementId(), draft->toElement().data);

        EditItemRequestModel editRequestModel(scene->pageIdx(), drawable->elementId(), newData);
        Request<EditItemRequestModel> editRequest(editOpId, editRequestModel);
        scene->controller().editElement(editRequest);
    }

}

QTransform EditTool::resizeTransform(
    const QRectF& from,
    const QRectF& /*to*/,
    const QPointF& /*pivot*/,
    const QPointF& mouse) const
{
    QPointF anchor;
    qreal dirX = 1.0;
    qreal dirY = 1.0;

    switch (_activeHandle) {
    case ResizeHandle::TopLeft:
        anchor = _origBounds.bottomRight();
        dirX = -1.0;
        dirY = -1.0;
        break;

    case ResizeHandle::TopRight:
        anchor = _origBounds.bottomLeft();
        dirX =  1.0;
        dirY = -1.0;
        break;

    case ResizeHandle::BottomLeft:
        anchor = _origBounds.topRight();
        dirX = -1.0;
        dirY =  1.0;
        break;

    case ResizeHandle::BottomRight:
        anchor = _origBounds.topLeft();
        dirX = 1.0;
        dirY = 1.0;
        break;

    default:
        return QTransform();
    }

    qreal dx = (mouse.x() - anchor.x()) * dirX;
    qreal dy = (mouse.y() - anchor.y()) * dirY;

    qreal sx = dx / _origBounds.width();
    qreal sy = dy / _origBounds.height();

    sx = std::max(0.01, sx);
    sy = std::max(0.01, sy);

    QTransform t;
    t.translate(anchor.x(), anchor.y());
    t.scale(sx, sy);
    t.translate(-anchor.x(), -anchor.y());

    return t;
}


EditTool::ResizeHandle EditTool::hitTestHandle(
    const QRectF& bounds,
    const QPointF& pos) const
{
    constexpr qreal r = 6.0;

    if (QRectF(bounds.topLeft() - QPointF(r,r), QSizeF(2*r,2*r)).contains(pos))
        return ResizeHandle::TopLeft;

    if (QRectF(bounds.topRight() - QPointF(r,r), QSizeF(2*r,2*r)).contains(pos))
        return ResizeHandle::TopRight;

    if (QRectF(bounds.bottomLeft() - QPointF(r,r), QSizeF(2*r,2*r)).contains(pos))
        return ResizeHandle::BottomLeft;

    if (QRectF(bounds.bottomRight() - QPointF(r,r), QSizeF(2*r,2*r)).contains(pos))
        return ResizeHandle::BottomRight;

    return ResizeHandle::None;
}
