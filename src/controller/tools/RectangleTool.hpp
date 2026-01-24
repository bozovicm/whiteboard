#pragma once
#include "Tool.hpp"
#include "RectangleDraft.hpp"
#include "RectangleItem.hpp"
#include <QUuid>
#include <memory>

class RectangleTool final : public Tool {
public:
    ~RectangleTool() override=default;
    void onMousePress(QGraphicsSceneMouseEvent*, PageScene*) override;
    void onMouseMove(QGraphicsSceneMouseEvent*, PageScene*) override;
    void onMouseRelease(QGraphicsSceneMouseEvent*, PageScene*) override;

private:
    QPointF _startPos;
    QUuid _pendingOpId;
    std::unique_ptr<RectangleDraft> _draft;
    RectangleItem* _item = nullptr;
};
