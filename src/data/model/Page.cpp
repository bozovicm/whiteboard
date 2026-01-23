#include "Page.hpp"
#include "DrawableElement.hpp"

qint32 Page::id() const {
    return _id;
}
void Page::id(qint32 id) {
    _id = id;
}
qint32 Page::size() const {
    return _elements.size();
}
QHash<QUuid, DrawableElement>& Page::elements() {
    return _elements;
}
void Page::addElement(DrawableElement element) {
// _elements.insert(element.id, element);
    _elements.insert(element.id,element);
}
void Page::removeElements(QVector<QUuid> listIds) {
    for (auto id: listIds) {
        _elements.remove(id);
    }
}
//ostavila
// const DrawableElement& Page::operator[](int idx) {
//     // provera da li je idx validan
//     return _elements[idx];
// }
