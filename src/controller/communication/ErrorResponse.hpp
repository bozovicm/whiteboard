#pragma once

#include "Response.hpp"

class ErrorResponse: public Response {
public:
    QString msg;

    ErrorResponse(QUuid pendingOpId, qint32 pageIdx, QString msg)
        : Response(pendingOpId, pageIdx, false), msg(msg) {}
};
