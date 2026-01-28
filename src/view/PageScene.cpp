#include <QPair>
#include "PageScene.hpp"
#include "Document.hpp"
#include "DrawableFactory.hpp"
#include "Controller.hpp"
#include "ToolManager.hpp"
#include "Tool.hpp"
#include "PageSize.hpp"
#include "DrawableItem.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "Operation.hpp"
#include "UiManager.hpp"
#include "OperationManager.hpp"

PageScene::PageScene(QObject* parent)
    : QGraphicsScene(parent),
      _pageTheme(UiManager::instance()->defaultTheme),
      _pageSize(UiManager::instance()->defaultSize) {
    initialize();
}
PageScene::PageScene(
    PageSize pageSize, PageTheme theme, qint32 pageIdx, QObject* parent)
    : QGraphicsScene(parent),
      _pageSize(pageSize),
      _pageIdx(pageIdx),
      _pageTheme(theme) {
    initialize();
}
PageScene::~PageScene() {
    delete _controller;
    delete _logger;
    delete _operationManager;
    /* TODO: delete all items */
    disconnect(
        Document::instance(), &Document::sendAddItemResponse,
        this, &PageScene::receiveAddItemResponse);
    disconnect(
        Document::instance(), &Document::sendRemoveItemResponse,
        this, &PageScene::receiveRemoveItemResponse);
    disconnect(
        Document::instance(), &Document::sendEditItemResponse,
        this, &PageScene::receiveEditItemResponse);
}
void PageScene::configureScene() {
    if (_pageSize.infinite) {
        constexpr qreal extent = 1e6;
        setSceneRect(-extent, -extent, extent*2, extent*2);
    }
    else {
        QRectF page(pageRect());
        setSceneRect(
            page.adjusted(-_margin, -_margin, _margin, _margin));
    }
}
void PageScene::initialize() {
    _controller = new Controller();
    _logger = new Logger();
    _operationManager = new OperationManager<PageScene>();

    configureScene();

    connect(
        Document::instance(), &Document::sendAddItemResponse,
        this, &PageScene::receiveAddItemResponse);
    connect(
        Document::instance(), &Document::sendRemoveItemResponse,
        this, &PageScene::receiveRemoveItemResponse);
    connect(
        Document::instance(), &Document::sendEditItemResponse,
        this, &PageScene::receiveEditItemResponse);
}

qint32 PageScene::pageIdx() const {
    return _pageIdx;
}

void PageScene::mousePressEvent(QGraphicsSceneMouseEvent *e) {
    if (!isInsidePage(e->scenePos())) {
        e->ignore();
        return;
    }
    auto& tool = ToolManager::instance()->activeTool();
    tool.onMousePress(e, this);
}
void PageScene::mouseMoveEvent(QGraphicsSceneMouseEvent *e) {
    QPointF pos = e->scenePos();
    /* ignore move events if there was no mouse press event prior to this */
    if (e->buttons() == Qt::NoButton || !isInsidePage(pos)) {
        e->ignore();
        return;
    }

    /* don't allow the cursor to escape page */
    QRectF bounds = this->sceneRect();
    if (pos.x() < bounds.left()) pos.setX(bounds.left());
    if (pos.y() < bounds.top()) pos.setY(bounds.top());
    if (pos.x() > bounds.right()) pos.setX(bounds.right());
    if (pos.y() > bounds.bottom()) pos.setY(bounds.bottom());

    auto& tool = ToolManager::instance()->activeTool();
    tool.onMouseMove(e, this);
}
void PageScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *e) {
    /* ignore release events if there was no mouse press event prior to this */
    /*if (e->buttons() == Qt::NoButton) {
        e->ignore();
        return;
    }*/

    auto& tool = ToolManager::instance()->activeTool();
    tool.onMouseRelease(e, this);
}

void PageScene::receiveAddItemResponse(const AddItemResponse& response) {
    if (response.pageIdx() != _pageIdx)
        return;
    /* ako operacija nije resena, to znaci da je response poslat preko
     * undo ili redo, pa moramo rucno da ga resimo */
    if (!_operationManager->resolve(response, this)) {
        if (!itemExists(response.element().id)) {
            auto item = DrawableFactory::create(response.element());
            addItem(item);
        }
        else {
            _logger->log(LogType::ERR, QString("item %1 already exists").arg(response.element().id.toString()), __FUNCTION__);
        }
    }
}

void PageScene::receiveRemoveItemResponse(const RemoveItemResponse &response) {
    if (response.pageIdx() != _pageIdx)
        return;
    /* ako operacija nije resena, to znaci da je response poslat preko
     * undo ili redo, pa moramo rucno da ga resimo */
    if (!_operationManager->resolve(response, this)) {
        if (itemExists(response.elementId())) {
            DrawableItem* item = _items[response.elementId()];
            removeItem(item);
        }
        else {
            _logger->log(LogType::ERR, QString("item %1 doesn't exist").arg(response.elementId().toString()), __FUNCTION__);
        }
    }
}
void PageScene::receiveEditItemResponse(const EditItemResponse &response) {
    if (response.pageIdx() != _pageIdx)
        return;
    /* ako operacija nije resena, to znaci da je response poslat preko
     * undo ili redo, pa moramo rucno da ga resimo */
    if (!_operationManager->resolve(response, this)) {
        if (_items.find(response.element().id) != _items.end()) {
            DrawableItem* item = _items[response.element().id];
            item->sync(response.element().data);
        }
        else {
            _logger->log(LogType::ERR, QString("item %1 doesn't exist").arg(response.element().id.toString()), __FUNCTION__);
        }
    }
}
void PageScene::receiveErrorResponse(const ErrorResponse &response) {
    if (response.pageIdx() != _pageIdx)
        return;

    _logger->log(LogType::ERR, response.msg, __FUNCTION__);
    if (auto* operation = _operationManager->get(response.pendingOpId())) {
        operation->rollback(this);
        _operationManager->remove(operation->id);
    }
    else {
        _logger->log(LogType::ERR, QString("operation" + response.pendingOpId().toString() + "doesn't exist"), __FUNCTION__);
    }
}
Controller& PageScene::controller() const {
    return *_controller;
}
OperationManager<PageScene>& PageScene::operationManager() {
    return *_operationManager;
}

void PageScene::removeItem(DrawableItem* item) {
    QGraphicsScene::removeItem(item);
    _items.remove(item->elementId());
}
void PageScene::addItem(DrawableItem* item) {
    _items.insert(item->elementId(), item);
    QGraphicsScene::addItem(item);
}

QRectF PageScene::pageRect() const {
    return QRectF(QPointF(0,0), _pageSize.size);
}

bool PageScene::isInsidePage(const QPointF &point) {
    return pageRect().contains(point);
}

bool PageScene::itemExists(QUuid itemId) {
    auto it = _items.find(itemId);
    return it != _items.end() && it.value()->scene() == nullptr;
}

PageTheme PageScene::theme() const {
    return _pageTheme;
}
PageSize PageScene::size() const {
    return _pageSize;
}
