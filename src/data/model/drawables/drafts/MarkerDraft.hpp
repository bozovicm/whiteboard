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
    MarkerDraft(const StrokeData& data);
    void update(const QPointF &scenePos) override;
    StrokeData data() const; // slcno kao stroke samo sa transparency alfa
    DrawableElement toElement() const override;
};
