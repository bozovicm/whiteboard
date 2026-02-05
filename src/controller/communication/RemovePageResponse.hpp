#pragma once

#include <QMetaType>
#include "Response.hpp"

class RemovePageResponse: public Response {
public:
    RemovePageResponse()
        : Response(QUuid(), -1, false) {}
    RemovePageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid)
        : Response(pendingOpId, pageIdx, valid) {}
};

Q_DECLARE_METATYPE(RemovePageResponse)
