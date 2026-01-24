#include "RectangleItem.hpp"
#include <QPainter>

RectangleItem::RectangleItem(const RectangleData& data)
    : _data(data) {}

QRectF RectangleItem::boundingRect() const {
    return _data.rect;
}

void RectangleItem::sync(const DrawableData& data) {
    if (const auto* rect = std::get_if<RectangleData>(&data)) {
        prepareGeometryChange();
        _data = *rect;
        update();
    }
}

DrawableData RectangleItem::getData() const {
    return _data;
}

void RectangleItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem*,
    QWidget*) {

    QPen pen(_data.strokeColor);
    pen.setWidthF(_data.strokeWidth);
    painter->setPen(pen);
    painter->setBrush(_data.fillColor);
    painter->drawRect(_data.rect);
}
