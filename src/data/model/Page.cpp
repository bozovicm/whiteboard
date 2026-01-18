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

//privremeno
DrawableElement* Page::findById(const QUuid& id) {
    for (auto& el : _elements)
        if (el.id == id)
            return &el;
    return nullptr;
}

void Page::moveElement(QUuid elementId, QPointF delta) {
    //bice promenjeno da koristi mapu
    DrawableElement* element = findById(elementId);
    if (!element) return;


    //nije jos testirano na svim tipovima
    std::visit([&](auto& data) {
        using T = std::decay_t<decltype(data)>;

        if constexpr (std::is_same_v<T, StrokeData>) {
            for (auto& p : data.points)
                p += delta;
        }
        else if constexpr (std::is_same_v<T, RectangleData>) {
            data.rect.translate(delta);
        }
        else if constexpr (std::is_same_v<T, LineData>) {
            data.start += delta;
            data.end += delta;

        }
    }, element->data);

}



//ostavila
// const DrawableElement& Page::operator[](int idx) {
//     // provera da li je idx validan
//     return _elements[idx];
// }
