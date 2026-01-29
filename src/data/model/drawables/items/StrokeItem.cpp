#include "StrokeItem.hpp"
#include "StrokeDraft.hpp"
#include <QPainter>
#include <QPainterPathStroker>
#include <algorithm>

StrokeItem::StrokeItem(QUuid elementId, const StrokeData& data)
    : DrawableItem(elementId), _data(data) {
    rebuildPath();
}
StrokeItem::StrokeItem(const StrokeData& data)
    : _data(data) {
    rebuildPath();
}

QRectF StrokeItem::boundingRect() const {
    return _cachedBoundingRect;
}

void StrokeItem::sync(const DrawableData& data){

    if (const auto* strokeData = std::get_if<StrokeData>(&data)) {


        prepareGeometryChange();
        int oldSize = _data.points.size();
        _data = *strokeData;
        int newSize = _data.points.size();

        if (newSize > oldSize && newSize >= 3) {
            const auto& pts = _data.points;
            QPointF p1 = pts[newSize - 2];
            QPointF mid = (p1 + pts[newSize - 1]) * 0.5;
            _path.quadTo(p1, mid);
            growBoundingRect(mid);
        } else {
            rebuildPath();
        }

        _shapeModified = true;
        update();

    }
    else {
        Q_ASSERT(false);
    }
}

void StrokeItem::rebuildPath() {
    _path = QPainterPath();


    const auto &pts = _data.points;
    if (pts.isEmpty()) {
        _cachedBoundingRect = QRectF();
        return;
    }

    _path.moveTo(pts[0]);
    for (int i = 1; i + 1 < pts.size(); ++i) {
        QPointF mid = (pts[i] + pts[i + 1]) * 0.5;
        _path.quadTo(pts[i], mid);
    }
    if (pts.size() >= 2)
        _path.lineTo(pts.last());


    qreal pad = std::max<qreal>(2.0, _data.thickness);
    _cachedBoundingRect = _path.boundingRect().adjusted(-pad, -pad, pad, pad);
    _shapeModified = true; // pravougaonik koji hvata nezavisno od thickness
}

void StrokeItem::growBoundingRect(const QPointF& pt) {
    qreal pad = std::max<qreal>(2.0, _data.thickness);
    _cachedBoundingRect |= QRectF(pt.x() - pad, pt.y() - pad, pad * 2, pad * 2);
    // dva pravougaonika stavlja u jedan bounding
}

// on click select shape daje oblast koja moze da se klikne
QPainterPath StrokeItem::shape() const {
    if (_shapeModified) {
        QPainterPathStroker stroker;
        stroker.setWidth(std::max<qreal>(2.0, _data.thickness));
        stroker.setCapStyle(Qt::RoundCap);
        stroker.setJoinStyle(Qt::RoundJoin);
        _strokedShapeCache = stroker.createStroke(_path);
        _shapeModified = false;
    }
    return _strokedShapeCache;
}

void StrokeItem::paint(
    QPainter *painter,
    const QStyleOptionGraphicsItem *option,
    QWidget *widget) {
    Q_UNUSED(option)
    Q_UNUSED(widget)


    if (option->state & QStyle::State_Selected) {
        QPen penSelect;

        penSelect.setStyle(Qt::DashLine);
        penSelect.setColor(Qt::blue);
        penSelect.setWidthF(2);
        //painter->setPen(penSelect);
        painter->drawRect(boundingRect());
    }

    QPen pen(_data.color, _data.thickness);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCosmetic(true);

    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setPen(pen);
    painter->drawPath(_path);
}

DrawableData StrokeItem::getData()const{
    return _data;
}

DrawableDraft* StrokeItem::getDraft() const {
    return new StrokeDraft(_elementId, _data);
}
