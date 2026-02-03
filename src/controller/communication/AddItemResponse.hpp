#pragma once

#include <QMetaType>
#include "Response.hpp"
#include "DrawableElement.hpp"

class AddItemResponse: public Response {
private:
    DrawableElement _element;

public:
    AddItemResponse()
        : Response(QUuid(), -1, false), _element() {}
    AddItemResponse(
        QUuid pendingOpId,
        qint32 pageIdx,
        bool valid,
        DrawableElement element): Response(pendingOpId, pageIdx, valid), _element(element) {}

    DrawableElement element() const {
        return _element;
    }
};

Q_DECLARE_METATYPE(AddItemResponse)
