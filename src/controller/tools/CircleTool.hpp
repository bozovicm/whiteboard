#pragma once

#include "Tool.hpp"
#include "CircleDraft.hpp"
#include "CircleItem.hpp"
#include <QUuid>
#include <memory>

class CircleTool final : public Tool {
public:
    ~CircleTool() override = default;
    void onMousePress(QGraphicsSceneMouseEvent*, PageScene*) override;
    void onMouseMove(QGraphicsSceneMouseEvent*, PageScene*) override;
    void onMouseRelease(QGraphicsSceneMouseEvent*, PageScene*) override;

private:
    QPointF _centerPos;
    QUuid _pendingOpId;
    std::unique_ptr<CircleDraft> _draft;
    CircleItem* _item = nullptr;
};
