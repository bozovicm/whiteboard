#include "View.hpp"
#include "PageScene.hpp"
#include "Document.hpp"
#include <QImage>//export
#include <QPainter>//export
#include <QKeyEvent>
#include "TextItem.hpp"
#include "ToolManager.hpp"
#include "TextTool.hpp"
#include <QMouseEvent>

View::View(QWidget *parent)
    : QGraphicsView(parent), _currentPageIdx(0) {
    PageScene* scene = new PageScene(PageSize::A4(), _currentPageIdx, this);
    _pageScenes.push_back(scene);
    setScene(scene);
    refitScene();

    connect(
        Document::instance(), &Document::sendViewResponse,
        this, &View::receiveResponse);

    setDragMode(QGraphicsView::NoDrag);
    setMouseTracking(true);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::Antialiasing);
    setAlignment(Qt::AlignCenter);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setDragMode(QGraphicsView::NoDrag);

    setFocusPolicy(Qt::StrongFocus); // Omogućava da View prima tastaturu
}
View::~View() {
    disconnect(
        Document::instance(), &Document::sendViewResponse,
        this, &View::receiveResponse);

    for (int i = 0; i < _pageScenes.size(); ++i)
        delete _pageScenes[i];
}

qint32 View::currentPageIdx() const {
    return _currentPageIdx;
}
void View::currentPageIdx(qint32 pageIdx) {
    _currentPageIdx = pageIdx;
    setScene(_pageScenes[_currentPageIdx]);
    fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
}
void View::nextPage() {
    if (_currentPageIdx + 1 < _pageScenes.size()) {
        setScene(_pageScenes[++_currentPageIdx]);
        fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
    }
}
void View::previousPage() {
    if (_currentPageIdx - 1 >= 0) {
        setScene(_pageScenes[--_currentPageIdx]);
        fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
    }
}
void View::receiveResponse(const Response& response) {

}
void View::resizeEvent(QResizeEvent* event) {
    QGraphicsView::resizeEvent(event);
    refitScene();
}
void View::refitScene() {
    if (scene()) fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
}



//dodato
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
//kraj


//export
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
//kraj

//dodato za TextTool
void View::mousePressEvent(QMouseEvent* event) {
    Tool* tool = &ToolManager::instance()->activeTool();
    if (auto* textTool = dynamic_cast<TextTool*>(tool)) {
        // commit samo ako klikneš van TextItem
        QGraphicsItem* clickedItem = itemAt(event->pos());
        if (!clickedItem) {
            textTool->commit(static_cast<PageScene*>(scene()));
        }
    }
    setFocus(Qt::MouseFocusReason);
    QGraphicsView::mousePressEvent(event);
}

void View::keyPressEvent(QKeyEvent* event) {
    Tool* tool = &ToolManager::instance()->activeTool();
    PageScene* currentScene = static_cast<PageScene*>(scene());
    if (auto* textTool = dynamic_cast<TextTool*>(tool)) {
        if (event->key() == Qt::Key_Backspace) {
            textTool->onBackspace();
        } else {
            const QString text = event->text();
            if (!text.isEmpty()) textTool->onTextInput(text, currentScene);
        }
        event->accept();
        return;
    }
    QGraphicsView::keyPressEvent(event);
}


//kraj
