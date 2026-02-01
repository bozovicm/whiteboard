#include "LineTool.hpp"
#include "LineItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "ToolManager.hpp"

LineTool::~LineTool() {

}

void LineTool::onMousePress(
    QGraphicsSceneMouseEvent *event,
    PageScene *scene) {

    /*
    _drawing = !_drawing;


    if (_drawing) {

        auto manager = ToolManager::instance();
        _draft = new LineDraft(manager->lineColor(), manager->lineThickness());
        _draft->begin(event->scenePos());
        _item = new LineItem(_draft->elementId(), _draft->data());

        _pendingOpId = QUuid::createUuid();
        _currentId = QUuid::createUuid();

        _item->elementId(_currentId);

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


    }*/

    _pendingOpId = QUuid::createUuid();
    auto manager = ToolManager::instance();
    _draft = std::make_unique<LineDraft>(manager->lineColor(), manager->lineThickness());
    _draft->begin(event->scenePos());

    _draft->update(event->scenePos());
    _item = new LineItem(_draft->elementId(), _draft->data());
    AddItemOperation* op = new AddItemOperation(_pendingOpId, scene->pageIdx(), _item);
    scene->addOperation(op);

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

    if (!_draft) return;
    AddItemRequestModel requestModel(scene->pageIdx(), _draft->toElement());
    Request<AddItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().addElement(request);
    _draft.reset();
    _item = nullptr;
}
