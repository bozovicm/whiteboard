#include "LineTool.hpp"
#include "LineItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "ToolManager.hpp"

LineTool::~LineTool() {
    if (_draft != nullptr) delete _draft;

}

void LineTool::onMousePress(
    QGraphicsSceneMouseEvent *event,
    PageScene *scene) {


    _drawing = !_drawing;


    if (_drawing) {

        auto manager = ToolManager::instance();
        _draft = new LineDraft(manager->lineColor(), manager->lineThickness());
        _draft->begin(event->scenePos());
        _item = new LineItem(_draft->elementId(), _draft->data());

        _pendingOpId = QUuid::createUuid();
        _currentId = QUuid::createUuid();

        _item->elementId() = _currentId;

        AddItemOperation* op = new AddItemOperation(_pendingOpId, scene->pageIdx(), _item);
        //qDebug() << "Added ID" << _pendingOpId;
        scene->addOperation(op);
    }


    if (!_drawing) {


        _drawing = false;

        _draft->update(event->scenePos());
        this->_item->sync(_draft->data());

        DrawableElement _elementFromDraft = _draft->toElement();
        _elementFromDraft.id = _currentId;

        AddItemRequestModel requestModel(scene->pageIdx(), _elementFromDraft);
        Request<AddItemRequestModel> request(_pendingOpId, requestModel);
        scene->controller().addElement(request);

        delete _draft;
        _draft = nullptr;


    }

}
void LineTool::onMouseMove(
    QGraphicsSceneMouseEvent *event,
    PageScene *scene) {
    if (!_draft) return;


    _draft->update(event->scenePos());
    this->_item->sync(_draft->data());
}
void LineTool::onMouseRelease(
    QGraphicsSceneMouseEvent *event,
    PageScene *scene) {
    //Nista//
}
