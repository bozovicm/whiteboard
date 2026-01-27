#include "Document.hpp"
#include "Page.hpp"
#include "DrawableElement.hpp"
#include "Response.hpp"
#include "AddItemResponse.hpp"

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
void Document::addElement(QUuid pendingOpId, qint32 pageIdx, DrawableElement element) {
    _pages[pageIdx]->addElement(element);
    AddItemResponse response(pendingOpId, pageIdx, true, element);
    emit sendAddItemResponse(response);
}
void Document::removeElement(QUuid pendingOpId, qint32 pageIdx, QUuid elementId) {
    _pages[pageIdx]->removeElement(elementId);
    RemoveItemResponse response(pendingOpId, pageIdx, true, elementId);
    emit sendRemoveItemResponse(response);
}
std::optional<DrawableElement> Document::getElement(qint32 pageIdx, QUuid elementId) const {
    return _pages[pageIdx]->getElement(elementId);
}

void Document::moveElement(QUuid requestId, qint32 pageIdx, QUuid elementId, QPointF delta) {
    _pages[pageIdx]->moveElement(elementId, delta);
    //Response response(requestId, pageIdx, elementId, delta)
}

//void Document::editElement(QUuid requestId, qint32 pageIdx, QUuid elementId, DrawableData newData) {
//    _pages[pageIdx]->editElement(elementId, newData);
//}
void Document::editElement(QUuid requestId, qint32 pageIdx, QUuid elementId, DrawableElement newElement) {
    _pages[pageIdx]->editElement(elementId, newElement);
}

void Document::moveElements(QUuid requestId, qint32 pageIdx, const QHash<QUuid, QPointF>& elementsDelta) {
    _pages[pageIdx]->moveElements(elementsDelta);
}
void Document::editElements(QUuid requestId, qint32 pageIdx, const QHash<QUuid, DrawableData>& elementsNewData) {
    _pages[pageIdx]->editElements(elementsNewData);
}

void Document::addPage(QUuid requestId, Page* page) {
    _pages.insert(page->id(), page);
    AddPageResponse response(requestId, page->id(), true);
    emit sendAddPageResponse(response);
}
Page* Document::getPage(qint32 pageIdx) const {
    // if (pageIdx < 0 || pageIdx > _pages.size())
        /* TODO */
    // else
    return _pages[pageIdx];
}
void Document::removePage(QUuid pendingOpId, qint32 pageIdx) {
    RemovePageResponse response(pendingOpId, pageIdx, true);
    if (_pages.size() - 1 < 0)
        response.valid(false);
    else
        _pages.removeAt(pageIdx);

    emit sendRemovePageResponse(response);
}
