#include "View.hpp"
#include "PageScene.hpp"
#include "Document.hpp"
#include "UiManager.hpp"
#include "AddPageOperation.hpp"
#include "AddPageRequestModel.hpp"
#include "RemovePageRequestModel.hpp"
#include "RemovePageOperation.hpp"
#include "EditPageOperation.hpp"
#include "EditPageRequestModel.hpp"
#include <QImage>//export
#include <QPainter>//export
#include <QTimer>

View::View(QWidget *parent)
    : QGraphicsView(parent), _currentPageIdx(0) {
    setDragMode(QGraphicsView::NoDrag);
    setMouseTracking(true);
    setRenderHint(QPainter::Antialiasing);
}

void View::initialize() {
    PageScene* scene = new PageScene(
        UiManager::instance()->defaultSize,
        UiManager::instance()->defaultTheme,
        _currentPageIdx, this);

    _controller = new Controller();
    _logger = new Logger();
    _operationManager = new OperationManager<View>;

    auto* um = UiManager::instance();
    um->cursorManager(new CursorManager(this));

    auto* op = _operationManager->create<AddPageOperation>(this, scene);

    AddPageRequestModel requestModel(scene->pageIdx(), scene->size(), scene->theme());
    Request<AddPageRequestModel> request(op->id, requestModel);
    _controller->addPage(request);

    scale(3.5*_zoomStep, 3.5*_zoomStep);
    connect(
        Document::instance(), &Document::sendAddPageResponse,
        this, &View::receiveAddPageResponse);
    connect(
        Document::instance(), &Document::sendRemovePageResponse,
        this, &View::receiveRemovePageResponse);
    connect(
        Document::instance(), &Document::sendEditPageResponse,
        this, &View::receiveEditPageResponse);


}

View::~View() {
    delete _controller;
    delete _logger;
    delete _operationManager;

    disconnect(
        Document::instance(), &Document::sendAddPageResponse,
        this, &View::receiveAddPageResponse);
    disconnect(
        Document::instance(), &Document::sendRemovePageResponse,
        this, &View::receiveRemovePageResponse);
    disconnect(
        Document::instance(), &Document::sendEditPageResponse,
        this, &View::receiveEditPageResponse);
}

qint32 View::currentPageIdx() const {
    return _currentPageIdx;
}
void View::setCurrentPage(qint32 pageIdx) {
    if (!pageExists(pageIdx)) {
        _logger->log(LogType::ERR, QString("page %1 doesn't exist").arg(pageIdx));
        return;
    }

    _currentPageIdx = pageIdx;
    setScene(_pageScenes[_currentPageIdx]);
    centerOn(currentPageScene()->pageRect().center());
    _logger->log(LogType::INFO, QString("page %1 set as current").arg(_currentPageIdx));
}
PageScene* View::currentPageScene() {
    if (!pageExists(_currentPageIdx)) {
        _logger->log(LogType::ERR, QString("page %1 doesn't exist").arg(_currentPageIdx));
        return nullptr;
    }
    else
        return _pageScenes[_currentPageIdx];
}
void View::nextPage() {
    setCurrentPage(_currentPageIdx + 1);
    _logger->log(LogType::INFO, QString("next page - %1").arg(_currentPageIdx));
}
void View::previousPage() {
    setCurrentPage(_currentPageIdx - 1);
    _logger->log(LogType::INFO, QString("prev page - %1").arg(_currentPageIdx));
}

void View::addPage(PageScene* page) {
    if (_pageScenes.empty())
        _pageScenes.push_back(page);
    else {
        _pageScenes.insert(page->pageIdx(), page);
        for (auto i = 0; i < _pageScenes.size(); ++i)
            _pageScenes[i]->pageIdx(i);
    }

    _logger->log(LogType::INFO, QString("page %1 added").arg(page->pageIdx()));
}

void View::removePage(qint32 pageIdx) {
    _pageScenes.removeAt(pageIdx);
    for (auto i = 0; i < _pageScenes.size(); ++i)
        _pageScenes[i]->pageIdx(i);
    _logger->log(LogType::INFO, QString("page %1 removed").arg(pageIdx));
}

void View::editPageSize(PageSize size) {
    auto* op = _operationManager->
        create<EditPageOperation>(this, _currentPageIdx,
            currentPageScene()->size(), size,
            currentPageScene()->theme(), currentPageScene()->theme());

    EditPageRequestModel requestModel(_currentPageIdx, size, currentPageScene()->theme());
    Request<EditPageRequestModel> request(op->id, requestModel);
    _controller->editPage(request);
}

void View::editPageTheme(PageTheme theme) {
    auto* op = _operationManager->
        create<EditPageOperation>(this, _currentPageIdx,
            currentPageScene()->size(), currentPageScene()->size(),
            currentPageScene()->theme(), theme);

    EditPageRequestModel requestModel(_currentPageIdx, currentPageScene()->size(), theme);
    Request<EditPageRequestModel> request(op->id, requestModel);
    _controller->editPage(request);
}

void View::receiveAddPageRequest() {
    PageScene* scene = new PageScene(
        UiManager::instance()->defaultSize,
        UiManager::instance()->defaultTheme,
        _currentPageIdx+1, this);

    auto* op = _operationManager->create<AddPageOperation>(this, scene);

    AddPageRequestModel requestModel(scene->pageIdx(), scene->size(), scene->theme());
    Request<AddPageRequestModel> request(op->id, requestModel);
    _controller->addPage(request);
}

void View::receiveRemovePageRequest() {
    auto* op = _operationManager->create<RemovePageOperation>(this, currentPageScene());

    RemovePageRequestModel requestModel(op->scene->pageIdx());
    Request<RemovePageRequestModel> request(op->id, requestModel);
    _controller->removePage(request);
}

void View::receiveAddPageResponse(const AddPageResponse& response) {
    if (!_operationManager->resolve(response, this)) {
        _logger->log(LogType::WARN, "View::addPageResponse no op not implemented");
        /* TODO */
    }
}
void View::receiveRemovePageResponse(const RemovePageResponse& response) {
    if (!_operationManager->resolve(response, this)) {
        _logger->log(LogType::WARN, "View::removePageResponse no op not implemented");
        /* TODO */
    }
}
void View::receiveEditPageResponse(const EditPageResponse &response) {
    if (!_operationManager->resolve(response, this)) {
        auto* scene = _pageScenes[response.pageIdx()];
        scene->size(response.size);
        scene->theme(response.theme);
        viewport()->update();

        emit sendUpdateSizesSelect(scene->size());
        emit sendUpdateThemesSelect(scene->theme());
    }
}
void View::receiveErrorResponse(const ErrorResponse &response) {
    if (response.pageIdx() != -1)
        return;

    _logger->log(LogType::ERR, response.msg);
    if (auto* operation = _operationManager->get(response.pendingOpId())) {
        operation->rollback(this);
        _operationManager->remove(response.pendingOpId());
    }
    else {
        _logger->log(LogType::ERR, QString("operation" + response.pendingOpId().toString() + "doesn't exist"));
    }
}

bool View::pageExists(qint32 pageIdx) {
    return (!_pageScenes.empty())
           && (pageIdx >= 0 && pageIdx < _pageScenes.size())
           && (_pageScenes[pageIdx] != nullptr);
}

void View::resizeEvent(QResizeEvent* event) {
    QGraphicsView::resizeEvent(event);

    if (!_resizeInProgress) {
        _resizeInProgress = true;

        QTimer::singleShot(100, this, [this]() { // popravka laga pri maksimizaciji (mnogo simultanih resize simultano)
            if (currentPageScene()) {
                centerOn(currentPageScene()->pageRect().center());
            }
            _resizeInProgress = false;
        });

    }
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

    emit sendUpdateCursorThickness();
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


void View::drawForeground(QPainter* painter, const QRectF&)
{
    if (!currentPageScene()) return;

    //QRectF sel = currentPageScene()->selectionBounds();
    QPen penSelect;
    PageScene* scene = currentPageScene();
    for (QGraphicsItem* it : scene->selectedItems()) {
        if (auto* d = dynamic_cast<DrawableItem*>(it)) {
            painter->drawRect(d->boundingRect());
        }
    }


}


const QVector<PageScene *>& View::pages() {
    return _pageScenes;
}

void View::receiveUndoRequest() {
    _controller->undo();
}
void View::receiveRedoRequest() {
    _controller->redo();
}
