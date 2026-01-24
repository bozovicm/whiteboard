#include "Page.hpp"
#include "DrawableElement.hpp"

Page::Page(qint32 id, PageSize size, PageTheme theme)
    : _id(id), _size(size), _theme(theme) {}

qint32 Page::id() const {
    return _id;
}
void Page::id(qint32 id) {
    _id = id;
}
QHash<QUuid, DrawableElement>& Page::elements() {
    return _elements;
}
void Page::addElement(DrawableElement element) {
    _elements.insert(element.id,element);
}
std::optional<DrawableElement> Page::getElement(QUuid id) const {
    auto it = _elements.find(id);
    if (it == _elements.end()) return std::nullopt;
    return it.value();
}
void Page::removeElements(QVector<QUuid> listIds) {
    for (auto id: listIds) {
        _elements.remove(id);
    }
}
void Page::removeElement(QUuid id) {
    if (_elements.find(id) != _elements.end()) _elements.remove(id);
}
