#pragma once

#include "DrawableDraft.hpp"
#include "DrawableData.hpp"
#include <QPointF>

class CircleDraft final : public DrawableDraft {
public:
    CircleDraft(const QPointF& centerPos);
    CircleDraft(QUuid elementId, const CircleData& data);

    void setStyle(const QColor& color, qreal thickness);
    void update(const QPointF& scenePos) override;

    const CircleData& data() const { return _data; }
    DrawableElement toElement() const override;

    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;

private:
    CircleData _data;
};
