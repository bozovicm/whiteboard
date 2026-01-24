#pragma once
#include "DrawableDraft.hpp"
#include "DrawableData.hpp"
#include <QRectF>

class RectangleDraft final : public DrawableDraft {
public:
    RectangleDraft(const QPointF& startPos);

    void updateRect(const QRectF& rect);   // već postoji
    DrawableElement toElement() const override;

    const RectangleData& data() const { return _data; }

    void update(const QPointF& scenePos) override;

private:
    RectangleData _data;
};

