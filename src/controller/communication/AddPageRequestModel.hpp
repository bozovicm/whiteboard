#pragma once

#include <QtTypes>
#include <QString>
#include "PageSize.hpp"
#include "PageTheme.hpp"

class AddPageRequestModel {
public:
    qint32 pageIdx;
    PageSize size;
    PageTheme theme;

    AddPageRequestModel(qint32 pageIdx, PageSize size, PageTheme theme)
        : pageIdx(pageIdx), size(size), theme(theme) {}
};
