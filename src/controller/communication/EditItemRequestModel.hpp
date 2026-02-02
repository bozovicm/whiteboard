#pragma once

#include "DrawableData.hpp"
#include "DrawableElement.hpp"
#include <QUuid>

class EditItemRequestModel {
public:
    qint32 pageIdx;
    QUuid elementId;
    DrawableData newData;
    DrawableElement newElement;

    //EditItemRequestModel(qint32 pageIdx, QUuid elementId, DrawableData data)
    //    : pageIdx(pageIdx), elementId(elementId), newData(std::move(data)) {}

    EditItemRequestModel(qint32 pageIdx, QUuid elementId, DrawableElement element)
        : pageIdx(pageIdx), elementId(elementId), newElement(element) {}

};
