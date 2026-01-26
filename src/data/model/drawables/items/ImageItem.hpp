#pragma once

#include "DrawableItem.hpp"
#include "DrawableData.hpp"
#include <QPixmap>

class ImageItem final : public DrawableItem {
public:
    explicit ImageItem(QUuid elementId, const ImageData& data);
    explicit ImageItem(const ImageData& data);

    QRectF boundingRect() const override;
    void sync(const DrawableData& data) override;
    DrawableData getData() const override;
    DrawableDraft* getDraft() const override;
    void paint(
        QPainter* painter,
        const QStyleOptionGraphicsItem* option,
        QWidget* widget) override;

private:
    ImageData _data;
    QPixmap _pixmap;
};
