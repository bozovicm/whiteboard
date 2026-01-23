#pragma once

#include "DrawableItem.hpp"
#include "DrawableData.hpp"
#include <QPainter>

class TextItem final : public DrawableItem {
public:
    explicit TextItem(const TextData& data);

    QRectF boundingRect() const override;
    void sync(const DrawableData& data)override;
    DrawableData getData() const override;
    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

private:
    TextData _data;
};




