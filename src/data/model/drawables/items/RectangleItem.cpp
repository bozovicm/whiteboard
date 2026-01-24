#include "RectangleItem.hpp"
#include <QPainter>

RectangleItem::RectangleItem(const RectangleData& data)
    : _data(data) {}

QRectF RectangleItem::boundingRect() const {
    qreal margin = _data.strokeWidth / 2.0;
    return _data.rect.adjusted(-margin, -margin, margin, margin); // da ne ostavlja tragove pri menjanju velicine dok se crta
}
void RectangleItem::sync(const DrawableData& data) {
    if (const auto* rectData = std::get_if<RectangleData>(&data)) {
        prepareGeometryChange(); // zamenjen redosled 
        _data = *rectData;
        update();
    }
    else {
        Q_ASSERT(false);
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
    pen.setJoinStyle(Qt::MiterJoin); // za debele linije da se lepo povezu uglovi
    painter->setPen(pen);
    painter->setBrush(_data.fillColor); 
    painter->drawRect(_data.rect);
}
