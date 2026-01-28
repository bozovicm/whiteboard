#pragma once
#include "DrawableDraft.hpp"

class MarkerDraft final : public DrawableDraft {
private:
    QVector<QPointF> _points;
    QColor _color;
    qreal _thickness;
    const qreal _minDistance = 4.0; // marker deblji

public:
    MarkerDraft(QColor color, qreal thickness);
    MarkerDraft(QUuid elementId, const StrokeData& data);
    void update(const QPointF &scenePos) override;
    StrokeData data() const; // slcno kao stroke samo sa transparency alfa
    DrawableElement toElement() const override;
    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;

};
