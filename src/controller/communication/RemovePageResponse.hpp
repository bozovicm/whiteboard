#pragma once

#include "Response.hpp"

class RemovePageResponse: public Response {
public:
    RemovePageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid)
        : Response(pendingOpId, pageIdx, valid) {}
};
