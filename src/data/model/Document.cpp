#include "Document.hpp"
#include "Page.hpp"
#include "DrawableElement.hpp"
#include "Response.hpp"

Document* Document::_instance = nullptr;

Document::~Document() {
    for (int i = 0; i < _pages.size(); ++i)
        delete _pages[i];
}

Document* Document::instance() {
    if (_instance == nullptr)
        _instance = new Document();
    return _instance;
}

Page& Document::operator [](int idx) {
    qDebug() << "page index: " << idx;
    qDebug() << "# pages: " << _pages.size();
    Q_ASSERT(idx >= 0 && idx < _pages.size());
    Q_ASSERT(_pages[idx] != nullptr);
    return *_pages[idx];
}
const Page& Document::operator[](int idx) const {
    qDebug() << "page index: " << idx;
    qDebug() << "# pages: " << _pages.size();
    Q_ASSERT(idx >= 0 && idx < _pages.size());
    Q_ASSERT(_pages[idx] != nullptr);
    return *_pages[idx];
}
qint32 Document::size() const {
    return _pages.size();
}
void Document::addElement(QUuid requestId, qint32 pageIdx, DrawableElement element) {
    _pages[pageIdx]->addElement(element);
    Response response(requestId, pageIdx, true);
    emit sendSceneResponse(response);
}
void Document::removeElements(QUuid requestId, qint32 pageIdx, QVector<QUuid> listIds) {
    _pages[pageIdx]->removeElements(listIds);
    Response response(requestId, pageIdx, true);
    emit sendSceneResponse(response);
}

void Document::moveElement(QUuid requestId, qint32 pageIdx, QUuid elementId, QPointF delta) {
    _pages[pageIdx]->moveElement(elementId, delta);
    //Response response(requestId, pageIdx, elementId, delta)
}

void Document::editElement(QUuid requestId, qint32 pageIdx, QUuid elementId, DrawableData newData) {
    _pages[pageIdx]->editElement(elementId, newData);
}

void Document::moveElements(QUuid requestId, qint32 pageIdx, const QHash<QUuid, QPointF>& elementsDelta) {
    _pages[pageIdx]->moveElements(elementsDelta);
}
void Document::editElements(QUuid requestId, qint32 pageIdx, const QHash<QUuid, DrawableData>& elementsNewData) {
    _pages[pageIdx]->editElements(elementsNewData);
}

void Document::addPage(QUuid requestId, Page* page) {
    _pages.push_back(page);
    Response response(requestId, true);
    emit sendViewResponse(response);
}
void Document::initialize() {
    Page* page = new Page();
    page->id(0);
    _pages.append(page);
}
