#pragma once
#include "Tool.hpp"
#include "PolygonDraft.hpp"
#include "PolygonItem.hpp"
#include <QUuid>
#include <memory>

class PolygonTool final : public Tool {
public:
    ~PolygonTool() override = default;
    void onMousePress(QGraphicsSceneMouseEvent*, PageScene*) override;
    void onMouseMove(QGraphicsSceneMouseEvent*, PageScene*) override;
    void onMouseRelease(QGraphicsSceneMouseEvent*, PageScene*) override;

private:
    QPointF _centerPos;
    QUuid _pendingOpId;
    std::unique_ptr<PolygonDraft> _draft;
    PolygonItem* _item = nullptr;
};