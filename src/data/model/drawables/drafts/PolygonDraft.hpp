#pragma once

#include "DrawableDraft.hpp"
#include "DrawableData.hpp"
#include <QPointF>
#include <QVector>

class PolygonDraft final : public DrawableDraft {
public:
    PolygonDraft(const QPointF& centerPos, int sides);
    PolygonDraft(QUuid elementId, const PolygonData& data);

    void setStyle(const QColor& color, qreal thickness);

    void update(const QPointF& scenePos) override;
    const PolygonData& data() const { return _data; }
    DrawableElement toElement() const override;

    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;

private:
    PolygonData _data;
    void updatePolygonPoints();
};