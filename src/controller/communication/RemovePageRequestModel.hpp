#pragma once

#include <QtTypes>

class RemovePageRequestModel {
public:
    qint32 pageIdx;

    RemovePageRequestModel(qint32 pageIdx)
        : pageIdx(pageIdx) {}
};
