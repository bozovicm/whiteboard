#pragma once

#include <QtTypes>
#include <QVector>
#include <QUuid>

class RemoveItemRequestModel {
public:
    qint32 pageIdx;
    QUuid elementId;

    RemoveItemRequestModel(qint32 pageIdx, QUuid elementId)
        : pageIdx(pageIdx), elementId(elementId) {}
};
