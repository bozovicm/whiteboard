#include "View.hpp"
#include "PageScene.hpp"
#include "Document.hpp"
#include "UiManager.hpp"
#include "AddPageOperation.hpp"
#include <QImage>//export
#include <QPainter>//export

View::View(QWidget *parent)
    : QGraphicsView(parent), _currentPageIdx(0) {
    PageScene* scene = new PageScene(UiManager::instance()->defaultSize, UiManager::instance()->defaultTheme, _currentPageIdx, this);
    _pageScenes.push_back(scene);
    setScene(scene);
    centerOn(scene->pageRect().center());
    scale(3.5*_zoomStep, 3.5*_zoomStep);

    connect(
        Document::instance(), &Document::sendAddPageResponse,
        this, &View::receiveAddPageResponse);
    connect(
        Document::instance(), &Document::sendRemovePageResponse,
        this, &View::receiveRemovePageResponse);

    setDragMode(QGraphicsView::NoDrag);
    setMouseTracking(true);
    setRenderHint(
        QPainter::Antialiasing);
    // setAlignment(Qt::AlignCenter);
    // setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    // setResizeAnchor(QGraphicsView::AnchorViewCenter);
    // setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setDragMode(QGraphicsView::NoDrag);
}
View::~View() {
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
void View::currentPageIdx(qint32 pageIdx) {
    _currentPageIdx = pageIdx;
    setScene(_pageScenes[_currentPageIdx]);
    centerOn(currentPageScene()->pageRect().center());
}
PageScene* View::currentPageScene() {
    return _pageScenes[_currentPageIdx];
}
void View::nextPage() {
    if (_currentPageIdx + 1 < _pageScenes.size()) {
        setScene(_pageScenes[++_currentPageIdx]);
        centerOn(currentPageScene()->pageRect().center());
    }
}
void View::previousPage() {
    if (_currentPageIdx - 1 >= 0) {
        setScene(_pageScenes[--_currentPageIdx]);
        centerOn(currentPageScene()->pageRect().center());
    }
}
void View::receiveAddPageResponse(const AddPageResponse& response) {

}
void View::receiveRemovePageResponse(const RemovePageResponse& response) {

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
    image.fill(Qt::white); // bela pozadina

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
