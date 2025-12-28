#include "LineItem.hpp"
#include "QPainterPath"

LineItem::LineItem(const LineData& data)
    : _data(data) {}

QRectF LineItem::boundingRect() const {
    QRectF rect = _path.boundingRect();

    //Bez ovoga ostaju tragovi
    qreal margin = _data.thickness;
    return rect.adjusted(-margin, -margin, margin, margin);
}
void LineItem::sync(LineData data) {
    prepareGeometryChange();
    _data = data;
    rebuildPath();
    update();
}

void LineItem::rebuildPath() {
    _path = QPainterPath();

    _path.moveTo(_data.start);
    _path.lineTo(_data.end);
}

void LineItem::paint(
    QPainter *painter,
    const QStyleOptionGraphicsItem *option,
    QWidget *widget) {



    QPen pen(_data.color, _data.thickness);
    painter->setPen(pen);
    painter->drawPath(_path);
}

