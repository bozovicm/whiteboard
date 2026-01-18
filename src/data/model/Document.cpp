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
void Document::removeElements(QUuid requestId, qint32 pageIdx, QVector<QUuid> listIds) {
    _pages[pageIdx]->removeElements(listIds);
    RemoveItemResponse response(requestId, pageIdx, true, QUuid());
    emit sendRemoveItemResponse(response);
}
void Document::addPage(QUuid requestId, Page* page) {
    _pages.push_back(page);
    AddPageResponse response(requestId, page->id(), true);
    emit sendAddPageResponse(response);
}
void Document::removePage(QUuid pendingOpId, qint32 pageIdx) {
    /** todo */
}
void Document::initialize() {
    Page* page = new Page();
    page->id(0);
    _pages.append(page);
}
