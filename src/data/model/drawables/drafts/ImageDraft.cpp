#include "ImageDraft.hpp"

ImageDraft::ImageDraft(const QString& path, const QPointF& startPos) {
    _data.filePath = path;
    _data.rect = QRectF(startPos, QSizeF(1, 1));
}

void ImageDraft::update(const QPointF& scenePos) {
    QRectF r(_data.rect.topLeft(), scenePos);
    _data.rect = r.normalized();
}

void ImageDraft::updateRect(const QRectF& rect) {
    _data.rect = rect;
}

DrawableElement ImageDraft::toElement() const {
    return DrawableElement{ _data };
}
