#include "Document.hpp"
#include "Page.hpp"
#include "DrawableElement.hpp"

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
void Document::destroy() {
    if (_instance == nullptr)
        return;
    delete _instance;
    _instance = nullptr;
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

void Document::editElement(QUuid pendingOpId, qint32 pageIdx, QUuid elementId, DrawableElement modified) {
    _pages[pageIdx]->editElement(elementId, modified);
    EditItemResponse response(pendingOpId, pageIdx, true, modified);
    emit sendEditItemResponse(response);
}

void Document::addPage(QUuid requestId, Page* page) {
    _pages.insert(page->id(), page);
    for (auto i = 0; i < _pages.size(); ++i)
        _pages[i]->id(i);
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
    else {
        _pages.removeAt(pageIdx);
        for (auto i = 0; i < _pages.size(); ++i)
            _pages[i]->id(i);
    }

    emit sendRemovePageResponse(response);
}
void Document::editPage(QUuid pendingOpId, qint32 pageIdx, PageSize size, PageTheme theme) {
    _pages[pageIdx]->size(size);
    _pages[pageIdx]->theme(theme);

    EditPageResponse response(pendingOpId, pageIdx, true, size, theme);
    emit sendEditPageResponse(response);
}

bool Document::pageExists(qint32 pageIdx) {
    return (!_pages.empty())
           && (pageIdx >= 0 && pageIdx < _pages.size())
           && (_pages[pageIdx] != nullptr);
}
bool Document::elementExists(qint32 pageIdx, QUuid elementId) {
    return _pages[pageIdx]->elements().find(elementId) != _pages[pageIdx]->elements().end();
}
