#pragma once

#include <memory>
#include "Tool.hpp"
#include "MarkerDraft.hpp"
#include <memory>

class MarkerItem;
class MarkerTool final : public Tool {
private:
    std::unique_ptr<MarkerDraft> _draft = nullptr;
    MarkerItem* _item = nullptr;
    QUuid _pendingOpId;
public:
    ~MarkerTool() override = default;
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