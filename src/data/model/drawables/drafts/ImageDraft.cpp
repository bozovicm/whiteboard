#include "ImageDraft.hpp"


ImageDraft::ImageDraft(const QString& path, const QPointF& startPos) {
    _data.filePath = path;
    _pixmap = QPixmap(path);

    // Calculate aspect ratio from actual image
    if (!_pixmap.isNull()) {
        _aspectRatio = static_cast<qreal>(_pixmap.width()) / _pixmap.height();
    } else {
        _aspectRatio = 1.0;
    }

    _data.rect = QRectF(startPos, QSizeF(1, 1));
}
ImageDraft::ImageDraft(QUuid elementId, const ImageData &data)
    : DrawableDraft(elementId) {
    _data = data;
    _pixmap = QPixmap(_data.filePath);

    if(!_pixmap.isNull()) {
        _aspectRatio = static_cast<qreal>(_pixmap.width()/_pixmap.height());
    }
    else {
        _aspectRatio = 1.;
    }
}

void ImageDraft::update(const QPointF& scenePos) {
    QRectF r(_data.rect.topLeft(), scenePos);
    r = r.normalized();
    updateRect(r);
}

void ImageDraft::updateRect(const QRectF& rect) {
    // Maintain aspect ratio by adjusting height based on width
    QRectF adjustedRect = rect;
    qreal newHeight = adjustedRect.width() / _aspectRatio;
    adjustedRect.setHeight(newHeight);
    _data.rect = adjustedRect;
}


DrawableElement ImageDraft::toElement() const {
    return DrawableElement(_elementId, _data );
}



void ImageDraft::move(const QPointF& delta) {


    ImageData data = _data;
    data.rect.translate(delta);
    _data.rect = data.rect;
}

void ImageDraft::resize(QTransform t, DrawableData data) {
    //ImageData data = _data;
    //data.rect = t.mapRect(data.rect);
    //updateRect(data.rect);
    if (const auto* imageData = std::get_if<ImageData>(&data)) {

        ImageData tempData = *imageData;
        tempData.rect = t.mapRect(tempData.rect);
        _data.rect = tempData.rect;

    }
}

void ImageDraft::setColor(const QColor& color) {}
void ImageDraft::setThickness(const qreal thickness) {}


