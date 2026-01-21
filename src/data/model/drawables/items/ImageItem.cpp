#include "ImageItem.hpp"
#include <QPainter>

ImageItem::ImageItem(const ImageData& data)
    : _data(data),
    _pixmap(data.filePath)
{
}

QRectF ImageItem::boundingRect() const {
    return _data.rect;
}

void ImageItem::sync(const DrawableData& data) {
    if (const auto* img = std::get_if<ImageData>(&data)) {
        prepareGeometryChange();
        _data = *img;
        update();
    }
}

DrawableData ImageItem::getData() const {
    return _data;
}

void ImageItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem *option,
    QWidget *widget) {
    if (_pixmap.isNull()) return;

    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    painter->drawPixmap(
        _data.rect,
        _pixmap,
        _pixmap.rect()
        );
}
