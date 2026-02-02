#pragma once

#include "Response.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"

class EditPageResponse: public Response {
public:
    PageSize size;
    PageTheme theme;

    EditPageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid, PageSize size, PageTheme theme)
        : Response(pendingOpId, pageIdx, valid), size(size), theme(theme) {}
};
