#pragma once

#include <QtTypes>
#include "PageSize.hpp"
#include "PageTheme.hpp"

class EditPageRequestModel {
public:
    qint32 pageIdx;
    PageSize size;
    PageTheme theme;

    EditPageRequestModel(qint32 pageIdx, PageSize size, PageTheme theme)
        : pageIdx(pageIdx), size(size), theme(theme) {}
};
