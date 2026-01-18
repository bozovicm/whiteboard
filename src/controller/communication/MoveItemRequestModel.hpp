#ifndef MOVEITEMREQUESTMODEL_HPP
#define MOVEITEMREQUESTMODEL_HPP

#include <QtTypes>
#include "DrawableElement.hpp"
#include "DrawableItem.hpp"

class MoveItemRequestModel {
public:
    qint32 pageIdx;
    QUuid elementId;
    QPointF delta;

    MoveItemRequestModel(qint32 pageIdx, QUuid elementId, QPointF delta)
        : pageIdx(pageIdx), elementId(elementId), delta(delta) {}
};

#endif // MOVEITEMREQUESTMODEL_HPP
