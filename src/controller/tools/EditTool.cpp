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
        if (auto* d = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(d);
            _startTransforms[d] = d->transform();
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
        item->setTransform(_startTransforms[item] * t, false);
}

void EditTool::onMouseRelease(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene)
{
    if (!_resizing)
        return;

    for (auto* item : _items) {

        const DrawableData oldData = item->getData();

        DrawableData newData = extractDataFromItem(item);


        item->setTransform(QTransform());

        QUuid opId = QUuid::createUuid();
        auto* op = new EditItemOperation(
            opId,
            scene->pageIdx(),
            item->elementId(),
            oldData,
            newData,
            item
            );

        scene->addOperation(op);

        scene->controller().editElement(
            Request<EditItemRequestModel>(
                opId,
                { scene->pageIdx(), item->elementId(), newData }
                )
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

DrawableData EditTool::changeDrawableDataColor(const DrawableData& data, const QColor& newColor) {
    return std::visit([&newColor](auto&& arg) -> DrawableData {
        using T = std::decay_t<decltype(arg)>;

        if constexpr (std::is_same_v<T, StrokeData>) {
            StrokeData newData = arg;
            newData.color = newColor;
            return newData;
        }
        else if constexpr (std::is_same_v<T, RectangleData>) {
            RectangleData newData = arg;
            newData.strokeColor = newColor;
            return newData;
        }
        else if constexpr (std::is_same_v<T, LineData>) {
            LineData newData = arg;
            newData.color = newColor;
            return newData;
        }
        else {
            return arg;
        }
    }, data);
}


void EditTool::changeColor(PageScene* scene) {


    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
        }
    }

    for (auto* drawable : _items) {

        //normalizeItemTransform(drawable);
        DrawableElement element = drawable->getData();
        DrawableData newData = changeDrawableDataColor(element.data, _color);
        //drawable->setPos(QPointF(0, 0));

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

        EditItemRequestModel editRequestModel(scene->pageIdx(), drawable->elementId(), newData);
        Request<EditItemRequestModel> editRequest(editOpId, editRequestModel);
        scene->controller().editElement(editRequest);
    }

}

DrawableData EditTool::changeDrawableDataWidth(const DrawableData& data, const qreal width) {
    return std::visit([&width](auto&& arg) -> DrawableData {
        using T = std::decay_t<decltype(arg)>;

        if constexpr (std::is_same_v<T, StrokeData>) {
            StrokeData newData = arg;
            newData.thickness = width;
            return newData;
        }
        else if constexpr (std::is_same_v<T, RectangleData>) {
            RectangleData newData = arg;
            newData.strokeWidth = width;
            return newData;
        }
        else if constexpr (std::is_same_v<T, LineData>) {
            LineData newData = arg;
            newData.thickness = width;
            return newData;
        }
        else {
            return arg;
        }
    }, data);
}


void EditTool::changeWidth(PageScene* scene) {


    for (QGraphicsItem* item : scene->selectedItems()) {
        if (auto* drawable = dynamic_cast<DrawableItem*>(item)) {
            _items.push_back(drawable);
        }
    }

    for (auto* drawable : _items) {

        //normalizeItemTransform(drawable);
        DrawableElement element = drawable->getData();
        DrawableData newData = changeDrawableDataWidth(element.data, _width);
        //drawable->setPos(QPointF(0, 0));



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

DrawableData EditTool::extractDataFromItem(DrawableItem* item)
{
    QTransform t = item->sceneTransform();

    if (auto* stroke = dynamic_cast<StrokeItem*>(item)) {
        StrokeData d = std::get<StrokeData>(stroke->getData());
        for (auto& p : d.points)
            p = t.map(p);
        return d;
    }

    if (auto* line = dynamic_cast<LineItem*>(item)) {
        LineData d = std::get<LineData>(line->getData());
        d.start = t.map(d.start);
        d.end   = t.map(d.end);
        return d;
    }

    if (auto* rect = dynamic_cast<RectangleItem*>(item)) {
        RectangleData d = std::get<RectangleData>(rect->getData());
        d.rect = t.mapRect(d.rect);
        return d;
    }

    if (auto* img = dynamic_cast<ImageItem*>(item)) {
        ImageData d = std::get<ImageData>(img->getData());
        d.rect = t.mapRect(d.rect);
        return d;
    }

    Q_UNREACHABLE();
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
