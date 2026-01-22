#include "TextItem.hpp"
#include <QPainter>

TextItem::TextItem(const TextData& data)
    : _data(data)
{
}

QRectF TextItem::boundingRect() const {
    return _data.rect;
}

DrawableData TextItem::getData() const {
    return _data;
}

void TextItem::sync(const DrawableData& data) {
    if (auto* textData = std::get_if<TextData>(&data)) {
        prepareGeometryChange();
        _data = *textData;

        // update bounding rect prema trenutnom tekstu i fontu
        QFontMetricsF metrics(_data.font);
        QRectF textRect = metrics.boundingRect(_data.text);
        _data.rect.setSize(textRect.size());

        update();
    }
}

void TextItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem* option,
    QWidget* widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    painter->setFont(_data.font);
    painter->setPen(_data.color);
    painter->drawText(_data.rect.topLeft(), _data.text);
}
