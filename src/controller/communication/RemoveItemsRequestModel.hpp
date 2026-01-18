#pragma once

#include <QtTypes>
#include <QVector>
#include <QUuid>

class RemoveItemsRequestModel {
public:
    qint32 pageIdx;
    QVector<QUuid> listIds;

    RemoveItemsRequestModel(qint32 pageIdx, QVector<QUuid> listIds)
        : pageIdx(pageIdx), listIds(listIds) {}
};
