#ifndef EDITITEMREQUESTMODEL_HPP
#define EDITITEMREQUESTMODEL_HPP

#include "DrawableData.hpp"
#include <QUuid>

class EditItemRequestModel {
public:
    qint32 pageIdx;
    QUuid elementId;
    DrawableData newData;

    EditItemRequestModel(qint32 pageIdx, QUuid elementId, DrawableData data)
        : pageIdx(pageIdx), elementId(elementId), newData(std::move(data)) {}
};

#endif // EDITITEMREQUESTMODEL_HPP
