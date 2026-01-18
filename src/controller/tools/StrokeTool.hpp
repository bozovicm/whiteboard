#pragma once

#include <memory>
#include "Tool.hpp"
#include "StrokeDraft.hpp"
#include "PageScene.hpp"

class StrokeItem;
class StrokeTool final: public Tool {
private:
    std::unique_ptr<StrokeDraft> _draft = nullptr;
    StrokeItem* _item = nullptr;
    QUuid _pendingOpId;
public:
    ~StrokeTool() override = default;
    void onMousePress(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;

    void onMouseMove(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;

    void onMouseRelease(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;
};
