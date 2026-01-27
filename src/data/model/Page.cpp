#include "Page.hpp"
#include "DrawableElement.hpp"
#include <QDebug>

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

//privremeno
DrawableElement* Page::findById(const QUuid& id) {
    for (auto& el : _elements)
        if (el.id == id)
            return &el;
    return nullptr;
}

void Page::moveElement(QUuid elementId, QPointF delta) {
    //bice promenjeno da koristi mapu
    //DrawableElement* element = findById(elementId);
    //if (!element) return;
    auto it = _elements.find(elementId);
    if (it == _elements.end())
        return;

    DrawableElement& element = it.value();

}


/*void Page::editElement(QUuid elementId, DrawableData data) {
    //DrawableElement* element = findById(elementId);
    //DrawableElement element = _elements[elementId];
    auto it = _elements.find(elementId);
    if (it == _elements.end())
        return;

    DrawableElement& element = it.value();
    element.data = data;
}*/

void Page::editElement(QUuid elementId, DrawableElement newElement) {
    //DrawableElement* element = findById(elementId);
    //DrawableElement element = _elements[elementId];
    auto it = _elements.find(elementId);
    if (it == _elements.end())
        return;

    DrawableElement& element = it.value();
    DrawableData newData = newElement.data;
    element.data = newData;

}

void Page::moveElements(const QHash<QUuid, QPointF>& elementsDelta) {
    for (auto it = elementsDelta.begin(); it != elementsDelta.end(); ++it) {
        moveElement(it.key(), it.value());
    }
}

void Page::editElements(const QHash<QUuid, DrawableData>& elementsNewData) {
    for (auto it = elementsNewData.begin(); it != elementsNewData.end(); ++it) {
        editElement(it.key(), it.value());
    }
}

//ostavila
// const DrawableElement& Page::operator[](int idx) {
//     // provera da li je idx validan
//     return _elements[idx];
// }
