#pragma once

#include "Response.hpp"
#include <QUuid>

class RemoveItemResponse: public Response {
private:
    QUuid _elementId;

public:
    RemoveItemResponse(
        QUuid pendingOpId,
        qint32 pageIdx,
        bool valid,
        QUuid elementId): Response(pendingOpId, pageIdx, valid),
            _elementId(elementId) {}

    QUuid elementId() const {
        return _elementId;
    }
};
