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
    if (!isInsidePage(pos)) {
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

void PageScene::addOperation(Operation<PageScene>* op) {
    // provera da li operacija vec postoji
    _stash.insert(op->id, op);
    op->commit(this);
}

Operation<PageScene>* PageScene::getOperation(QUuid pendingOpId) {
    return _stash[pendingOpId];
}

void PageScene::receiveAddItemResponse(const AddItemResponse& response) {
    if (response.pageIdx() != _pageIdx)
        return;
    /* ako operacija nije resena, to znaci da je response poslat preko
     * undo ili redo, pa moramo rucno da ga resimo */
    if (!resolveOperation(response)) {
        auto item = DrawableFactory::create(response.element());
        _items.insert(item->elementId(), item);
        addItem(item);
    }
    // log da ne postoji item
}

void PageScene::receiveRemoveItemResponse(const RemoveItemResponse &response) {
    if (response.pageIdx() != _pageIdx)
        return;
    /* ako operacija nije resena, to znaci da je response poslat preko
     * undo ili redo, pa moramo rucno da ga resimo */
    if (!resolveOperation(response)) {
        DrawableItem* item = _items[response.elementId()];
        _items.remove(response.elementId());
        removeItem(item);
    }
    // log da ne postoji item
}
void PageScene::receiveEditItemResponse(const EditItemResponse &response) {
    if (response.pageIdx() != _pageIdx)
        return;
    /* ako operacija nije resena, to znaci da je response poslat preko
     * undo ili redo, pa moramo rucno da ga resimo */
    if (!resolveOperation(response)) {
        if (_items.find(response.element().id) != _items.end()) {
            DrawableItem* item = _items[response.element().id];
            item->sync(response.element().data);
        }
        // log da ne postoji item
    }
}
void PageScene::receiveErrorResponse(const ErrorResponse &response) {
    if (response.pageIdx() != _pageIdx)
        return;

    _logger->log(LogType::ERR, response.msg);
    if (_stash.find(response.pendingOpId()) != _stash.end()) {
        auto* operation = _stash[response.pendingOpId()];
        operation->rollback(this);
        delete _stash[response.pendingOpId()];
        _stash.remove(response.pendingOpId());
    }
    else {
        _logger->log(LogType::ERR, QString("operation" + response.pendingOpId().toString() + "doesn't exist"));
    }
}
Controller& PageScene::controller() const {
    return *_controller;
}

void PageScene::removeItem(DrawableItem* item) {
    // provera da li item postoji
    QGraphicsScene::removeItem(item);
    _items.remove(item->elementId());
}
void PageScene::addItem(DrawableItem* item) {
    // provera da li item postoji
    _items.insert(item->elementId(), item);
    QGraphicsScene::addItem(item);
}

QRectF PageScene::pageRect() const {
    return QRectF(QPointF(0,0), _pageSize.size);
}
bool PageScene::isInsidePage(const QPointF &point) {
    return pageRect().contains(point);
}
bool PageScene::resolveOperation(const Response& response) {
    bool resolved = false;
    if (response.pendingOpId() != QUuid() && _stash.find(response.pendingOpId()) != _stash.end()) {
        Operation<PageScene>* operation = _stash[response.pendingOpId()];
        if (!response.valid())
            operation->rollback(this);

        delete _stash[response.pendingOpId()];
        _stash.remove(response.pendingOpId());
        resolved = true;
    }

    return resolved;
}
PageTheme PageScene::theme() const {
    return _pageTheme;
}
PageSize PageScene::size() const {
    return _pageSize;
}
