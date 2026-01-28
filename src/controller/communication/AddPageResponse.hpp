#pragma once

#include "Response.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"

class AddPageResponse: public Response {
public:
    PageSize size;
    PageTheme theme;
    AddPageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid)
        : Response(pendingOpId, pageIdx, valid), size(size), theme(theme) {}
};
