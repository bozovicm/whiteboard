#include "ImageItem.hpp"
#include "ImageDraft.hpp"
#include <QPainter>

ImageItem::ImageItem(QUuid elementId, const ImageData& data)
    : DrawableItem(elementId), _data(data), _pixmap(data.filePath) {}
ImageItem::ImageItem(const ImageData& data)
    : _data(data), _pixmap(data.filePath) {}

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
DrawableDraft* ImageItem::getDraft() const {
    return new ImageDraft(_elementId, _data);
}

void ImageItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem *option,
    QWidget *widget) {
    if (_pixmap.isNull()) return;

    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    if (option->state & QStyle::State_Selected) {
        QPen penSelect;

        //penSelect.setStyle(Qt::DashLine);
        //penSelect.setColor(Qt::blue);
        penSelect.setWidthF(2);
        painter->setPen(penSelect);
        painter->drawRect(boundingRect());
    }

    painter->drawPixmap(
        _data.rect,
        _pixmap,
        _pixmap.rect()
        );
}
