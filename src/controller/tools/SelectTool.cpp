#include "SelectTool.hpp"
#include "PageScene.hpp"
#include "Controller.hpp"
#include "DrawableItem.hpp"
#include "Request.hpp"
#include "EditItemOperation.hpp"


void SelectTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    /*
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
    */

        _items.clear();
        _drafts.clear();
        _startPositions.clear();
        _startTransforms.clear();
        _originalData.clear();

        _pressScenePos = event->scenePos();
        _lastScenePos  = event->scenePos();

        // --- Selection logic (your original) ---
        QGraphicsItem* item = scene->itemAt(event->scenePos(), QTransform());
        auto* drawable = dynamic_cast<DrawableItem*>(item);

        //if (!item) {
            //scene->clearSelection();
            //_mode = Mode::Idle;
        //    return;
        //}

        if (drawable) {
            drawable->setSelected(true);
        }

        // collect selected
        for (QGraphicsItem* it : scene->selectedItems()) {
            if (auto* d = dynamic_cast<DrawableItem*>(it)) {
                _items.push_back(d);
                _startPositions[d] = d->pos();
                _startTransforms[d] = d->transform();
                _originalData[d->elementId()] = d->getData();
                _drafts[d->elementId()] = d->getDraft();
            }
        }

        if (_items.isEmpty()) {
            _mode = Mode::Idle;
            return;
        }

        _origBounds = selectionBounds(scene);
        _activeHandle = hitTestHandle(_origBounds, _pressScenePos);

        //qDebug() <<_activeHandle;

        // create single edit operation
        // auto* op = new EditItemOperation(
        //     _pendingOpId,
        //     scene->pageIdx(),
        //     _items.first()->elementId(),
        //     _originalData[_items.first()->elementId()],
        //     _originalData[_items.first()->elementId()],
        //     _items.first()
        //     );
        // scene->addOperation(op);
        auto* op = scene->operationManager().create<EditItemOperation>(
            scene,
            scene->pageIdx(),
            _originalData[_items.first()->elementId()],
            _originalData[_items.first()->elementId()],
            _items.first());
        _pendingOpId = op->id;

        if (_activeHandle != ResizeHandle::None) {
            _mode = Mode::Resizing;
            _resizing = true;
            _currentBounds = _origBounds;
            qDebug() << "resizing";
        } else {

            if (!item) {
                scene->clearSelection();
                _mode = Mode::Idle;
                return;
            }

            if (drawable) {
                drawable->setSelected(true);
                _mode = Mode::Moving;
                qDebug() << "moving";
                return;
            }


            //qDebug() << "moving";
        }

        if (!item) {
            //scene->clearSelection();
            //_mode = Mode::Idle;
            return;
        }

        //if (drawable) {
        //    drawable->setSelected(true);
        //}

}

void SelectTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    /*if (!_selecting) return;


    QGraphicsItem* item = scene->itemAt(event->scenePos(), QTransform());
    auto* drawable = dynamic_cast<DrawableItem*>(item);


    if (drawable) {
        scene->clearSelection();
        drawable->setSelected(true);
    }*/

    if (_mode == Mode::Idle || _items.isEmpty())
        return;

    if (_mode == Mode::Moving) {
        QPointF delta = event->scenePos() - _lastScenePos;

        for (auto* item : _items) {
            auto* draft = _drafts[item->elementId()];
            draft->move(delta);
            scene->operationManager().get(_pendingOpId)
                ->update(item->elementId(), draft->toElement().data);
        }

        _lastScenePos = event->scenePos();
    }

    if (_mode == Mode::Resizing) {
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
        QTransform t = resizeTransform(_origBounds, _currentBounds, pivot, event->scenePos());

        for (auto* item : _items) {
            auto* draft = _drafts[item->elementId()];
            DrawableData data = _originalData[item->elementId()];
            draft->resize(_startTransforms[item] * t, data);
            scene->operationManager().get(_pendingOpId)
                ->update(item->elementId(), draft->toElement().data);
        }
    }


}

void SelectTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{

    //_selecting = false;
    if (_items.isEmpty())
        return;

    for (auto* item : _items) {
        if (_mode == Mode::Resizing) {
            qDebug() << "resize end";
            QPointF pivot = _origBounds.center();
            QPointF mouse = event->scenePos();
            QTransform t = resizeTransform(_origBounds, _currentBounds, pivot, mouse);
            DrawableDraft* draft = item->getDraft();
            DrawableData data = _originalData[item->elementId()];

            DrawableElement newElement = draft->toElement();
            DrawableData newData = newElement.data;

            draft->resize(_startTransforms[item] * t, data);
            scene->operationManager().get(_pendingOpId)->update(item->elementId(), newData);

            EditItemRequestModel request(
                scene->pageIdx(),
                item->elementId(),
                newElement);


            scene->controller().editElement(
                Request<EditItemRequestModel>(_pendingOpId, request)
                );
        } else if (_mode == Mode::Moving) {

            qDebug() << "move end";
            QPointF delta = event->scenePos() - _lastScenePos;


            DrawableDraft* draft = _drafts[item->elementId()];
            draft->move(delta);

            DrawableElement newElement = draft->toElement();
            DrawableData newData = newElement.data;

            if (auto* op = scene->operationManager().get(_pendingOpId))
                op->update(item->elementId(), newData);

            EditItemRequestModel request(
                scene->pageIdx(),
                item->elementId(),
                newElement);


            scene->controller().editElement(
                Request<EditItemRequestModel>(_pendingOpId, request)
                );

        }
    }

    _drafts.clear();
    _items.clear();
    _startPositions.clear();
    _startTransforms.clear();
    _originalData.clear();

    _mode = Mode::Idle;
    _resizing = false;
    _activeHandle = ResizeHandle::None;

}

QRectF SelectTool::selectionBounds(PageScene* scene) const {
    QRectF bounds;
    for (QGraphicsItem* item : scene->selectedItems()) {
        bounds |= item->sceneBoundingRect();
    }
    return bounds;
}




QTransform SelectTool::resizeTransform(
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


SelectTool::ResizeHandle SelectTool::hitTestHandle(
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
