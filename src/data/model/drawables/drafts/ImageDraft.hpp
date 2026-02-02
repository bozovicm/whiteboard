#pragma once

#include "DrawableDraft.hpp"
#include "DrawableElement.hpp"
#include "DrawableData.hpp"
#include <QRectF>
#include <QString>
#include <QPixmap>

class ImageDraft final : public DrawableDraft {
public:
    ImageDraft(const QString& path, const QPointF& startPos);
    ImageDraft(QUuid elementId, const ImageData& data);
    void update(const QPointF& scenePos) override;
    DrawableElement toElement() const override;
    const ImageData& data() const { return _data; }

    void updateRect(const QRectF& rect);

    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;

private:
    ImageData _data;
    QPixmap _pixmap;
    qreal _aspectRatio = 1.0;
};
