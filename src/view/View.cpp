#include "View.hpp"
#include "PageScene.hpp"
#include "Document.hpp"
#include "UiManager.hpp"
#include "AddPageOperation.hpp"
#include "AddPageRequestModel.hpp"
#include "RemovePageRequestModel.hpp"
#include "RemovePageOperation.hpp"
#include <QImage>//export
#include <QPainter>//export

View::View(QWidget *parent)
    : QGraphicsView(parent), _currentPageIdx(0) {
    PageScene* scene = new PageScene(
        UiManager::instance()->defaultSize,
        UiManager::instance()->defaultTheme,
        _currentPageIdx, this);
    scale(3.5*_zoomStep, 3.5*_zoomStep);

    _controller = new Controller();
    _logger = new Logger();

    auto pendingOpId = QUuid::createUuid();
    AddPageOperation* op = new AddPageOperation(pendingOpId, scene);
    addOperation(op);

    AddPageRequestModel requestModel(scene->pageIdx(), scene->size(), scene->theme());
    Request<AddPageRequestModel> request(pendingOpId, requestModel);
    _controller->addPage(request);

    connect(
        Document::instance(), &Document::sendAddPageResponse,
        this, &View::receiveAddPageResponse);
    connect(
        Document::instance(), &Document::sendRemovePageResponse,
        this, &View::receiveRemovePageResponse);

    setDragMode(QGraphicsView::NoDrag);
    setMouseTracking(true);
    setRenderHint(QPainter::Antialiasing);
}

View::~View() {
    delete _controller;
    delete _logger;
    /* TODO: delete all page scenes */
    disconnect(
        Document::instance(), &Document::sendAddPageResponse,
        this, &View::receiveAddPageResponse);
    disconnect(
        Document::instance(), &Document::sendRemovePageResponse,
        this, &View::receiveRemovePageResponse);

    for (int i = 0; i < _pageScenes.size(); ++i)
        delete _pageScenes[i];
}

qint32 View::currentPageIdx() const {
    return _currentPageIdx;
}
void View::setCurrentPage(qint32 pageIdx) {
    // provera da li postoji stranica
    // log promene
    _currentPageIdx = pageIdx;
    setScene(_pageScenes[_currentPageIdx]);
    centerOn(currentPageScene()->pageRect().center());
}
PageScene* View::currentPageScene() {
    // provera da li postoji stranica
    return _pageScenes[_currentPageIdx];
}
void View::nextPage() {
    // log promene
    if (_currentPageIdx + 1 < _pageScenes.size()) {
        setCurrentPage(_currentPageIdx + 1);
    }
}
void View::previousPage() {
    // log promene
    if (_currentPageIdx - 1 >= 0) {
        setCurrentPage(_currentPageIdx - 1);
    }
}

void View::addPage(PageScene* page) {
    // log promene
    if (_pageScenes.empty())
        _pageScenes.push_back(page);
    else
        _pageScenes.insert(page->pageIdx(), page);
}
void View::removePage(qint32 pageIdx) {
    _pageScenes.removeAt(pageIdx);
}

void View::receiveAddPageRequest() {
    PageScene* scene = new PageScene(
        UiManager::instance()->defaultSize,
        UiManager::instance()->defaultTheme,
        _currentPageIdx+1, this);

    auto pendingOpId = QUuid::createUuid();
    AddPageOperation* op = new AddPageOperation(pendingOpId, scene);
    addOperation(op);

    AddPageRequestModel requestModel(scene->pageIdx(), scene->size(), scene->theme());
    Request<AddPageRequestModel> request(pendingOpId, requestModel);
    _controller->addPage(request);
}

void View::receiveRemovePageRequest() {
    auto pendingOpId = QUuid::createUuid();
    RemovePageOperation* op = new RemovePageOperation(pendingOpId, _pageScenes[_currentPageIdx]);
    addOperation(op);

    RemovePageRequestModel requestModel(_currentPageIdx);
    Request<RemovePageRequestModel> request(pendingOpId, requestModel);
    _controller->removePage(request);
}

void View::receiveAddPageResponse(const AddPageResponse& response) {
    if (!resolveOperation(response)) {
        _logger->log(LogType::WARN, "View::addPageResponse no op not implemented");
        /* TODO */
    }
}
void View::receiveRemovePageResponse(const RemovePageResponse& response) {
    if (!resolveOperation(response)) {
        _logger->log(LogType::WARN, "View::removePageResponse no op not implemented");
        /* TODO */
    }
}
void View::receiveErrorResponse(const ErrorResponse &response) {
    if (response.pageIdx() != -1)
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
bool View::resolveOperation(const Response &response) {
    bool resolved = false;
    if (response.pendingOpId() != QUuid()) {
        Operation<View>* operation = _stash[response.pendingOpId()];
        if (!response.valid())
            operation->rollback(this);

        delete _stash[response.pendingOpId()];
        _stash.remove(response.pendingOpId());
        resolved = true;
    }

    return resolved;
}

void View::resizeEvent(QResizeEvent* event) {
    QGraphicsView::resizeEvent(event);
    centerOn(currentPageScene()->pageRect().center());
}

void View::wheelEvent(QWheelEvent* event)
{
    if (event->angleDelta().y() == 0)
        return;

    qreal factor = (event->angleDelta().y() > 0)
                       ? _zoomStep
                       : 1.0 / _zoomStep;

    qreal newZoom = _currentZoom * factor;

    if (newZoom < _minZoom || newZoom > _maxZoom)
        return;

    scale(factor, factor);
    _currentZoom = newZoom;
}

void View::exportCurrentPageAsImage(const QString& filePath)
{
    if (!scene())
        return;

    QRectF sceneRect = scene()->sceneRect();

    QImage image(
        sceneRect.size().toSize(),
        QImage::Format_ARGB32
        );
    image.fill(currentPageScene()->theme().pageColor);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);

    scene()->render(
        &painter,
        QRectF(),
        sceneRect
        );

    image.save(filePath);
}

void View::drawBackground(QPainter *painter, const QRectF &rect) {
    setBackgroundBrush(currentPageScene()->theme().backgroundColor);
    QGraphicsView::drawBackground(painter, rect);
    painter->fillRect(currentPageScene()->pageRect(), currentPageScene()->theme().pageColor);
}

const QVector<PageScene *>& View::pages() {
    return _pageScenes;
}

void View::addOperation(Operation<View>* op) {
    // provera da li operacija vec postoji
    _stash.insert(op->id, op);
    op->commit(this);
}
Operation<View>* View::getOperation(QUuid pendingOpId) const {
    // log ako ne postoji
    if (_stash.find(pendingOpId) != _stash.end())
        return _stash[pendingOpId];
    else
        return nullptr;
}
void View::receiveUndoRequest() {
    _controller->undo();
}
void View::receiveRedoRequest() {
    _controller->redo();
}
