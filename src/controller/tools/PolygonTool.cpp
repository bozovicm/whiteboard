#include "PolygonTool.hpp"
#include "PageScene.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include <QGraphicsSceneMouseEvent>
#include "ToolManager.hpp"
#include "toolbar/ToolBarView.hpp"
#include "AddItemResponse.hpp"

void PolygonTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {
    _centerPos = event->scenePos();
    
    auto manager = ToolManager::instance();
    int sides = manager->polygonSides();
    _draft = std::make_unique<PolygonDraft>(_centerPos, sides);
    _item = new PolygonItem(_draft->elementId(), _draft->data());
    _draft->setStyle(manager->lineColor(), manager->lineThickness());

    // AddItemOperation* op = new AddItemOperation(_pendingOpId, scene->pageIdx(), _item);
    // scene->addOperation(op);
    auto* op = scene->operationManager().create<AddItemOperation>(
        scene, scene->pageIdx(), _item);
    _pendingOpId = op->id;
}

void PolygonTool::onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    if (!_draft || !_item) return;

    QPointF center = _draft->data().center;
    QRectF page = scene->pageRect();
    qreal halfStroke = _draft->data().strokeWidth / 2.0;

    qreal distLeft   = center.x() - (page.left() + halfStroke);
    qreal distRight  = (page.right() - halfStroke) - center.x();
    qreal distTop    = center.y() - (page.top() + halfStroke);
    qreal distBottom = (page.bottom() - halfStroke) - center.y();
    qreal maxAllowedRadius = std::max(0.0, std::min({distLeft, distRight, distTop, distBottom}));

    qreal dx = event->scenePos().x() - center.x();
    qreal dy = event->scenePos().y() - center.y();
    qreal targetRadius = std::sqrt(dx * dx + dy * dy);
    qreal fixedRadius = std::min(targetRadius, maxAllowedRadius);

    QPointF updatePos = center;
    if (targetRadius > 1e-6) {
        updatePos += (event->scenePos() - center) * (fixedRadius / targetRadius);
    }

    _draft->update(updatePos);

    if (auto* op = scene->operationManager().get(_pendingOpId)){
        op->update(_draft->elementId(), _draft->data());
    }
}

void PolygonTool::onMouseRelease(QGraphicsSceneMouseEvent*,PageScene* scene){
    if (!_draft || !_item) return;
    if (_draft->data().radius > 2.0) {
        AddItemRequestModel request(
            scene->pageIdx(),
            _draft->toElement()
            );
        scene->controller().addElement(
            Request<AddItemRequestModel>(_pendingOpId, request)
            );
    } 
    else {
        AddItemResponse response(_pendingOpId, scene->pageIdx(), false, _draft->toElement());
        scene->receiveAddItemResponse(response);
        _item = nullptr;
    }

    _draft.reset();
}
