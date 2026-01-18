#pragma once

#include "Response.hpp"

class AddPageResponse: public Response {
public:
    AddPageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid)
        : Response(pendingOpId, pageIdx, valid) {}
};
