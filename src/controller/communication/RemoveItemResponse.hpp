#pragma once

#include "Response.hpp"
#include <QMetaType>

class RemoveItemResponse: public Response {
private:
    QUuid _elementId;

public:
    RemoveItemResponse()
        : Response(QUuid(), -1, false), _elementId(QUuid()) {}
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

Q_DECLARE_METATYPE(RemoveItemResponse)
