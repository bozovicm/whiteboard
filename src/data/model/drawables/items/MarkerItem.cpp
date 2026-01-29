#include "MarkerItem.hpp"
#include "MarkerDraft.hpp"
#include <QPainter>

MarkerItem::MarkerItem(QUuid elementId, const StrokeData& data)
    : DrawableItem(elementId), _data(data) {
    rebuildPath();
}

QRectF MarkerItem::boundingRect() const { 
    return _cachedBoundingRect; 
}

void MarkerItem::sync(const DrawableData& data) {
    if (const auto* sData = std::get_if<StrokeData>(&data)) {
        prepareGeometryChange();
        _data = *sData;
        rebuildPath();
        update();
    }
}

void MarkerItem::rebuildPath() {

    _path = QPainterPath();

    if (_data.points.isEmpty()) return;

    _path.moveTo(_data.points[0]);
    for (int i = 1; i < _data.points.size(); ++i) {
        _path.lineTo(_data.points[i]); 
    }
    qreal pad = _data.thickness;
    _cachedBoundingRect = _path.boundingRect().adjusted(-pad, -pad, pad, pad);
}

void MarkerItem::paint(
    QPainter *painter, 
    const QStyleOptionGraphicsItem *option, 
    QWidget *widget) {
        Q_UNUSED(option) 
        Q_UNUSED(widget)
    

        QPen pen(_data.color, _data.thickness);
        pen.setCapStyle(Qt::FlatCap); 
        pen.setJoinStyle(Qt::RoundJoin);
        pen.setCosmetic(true);

        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setPen(pen);
        painter->drawPath(_path);
    }

DrawableData MarkerItem::getData() const { 
    return _data; 
}
DrawableDraft* MarkerItem::getDraft() const {
    return new MarkerDraft(_elementId, _data);
}
