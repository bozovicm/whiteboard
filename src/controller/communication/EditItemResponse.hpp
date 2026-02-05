#pragma once

#include <QMetaType>
#include "Response.hpp"
#include "DrawableElement.hpp"

class EditItemResponse: public Response {
private:
    DrawableElement _element;

public:
    EditItemResponse()
        : Response(QUuid(), -1, false), _element() {}
    EditItemResponse(
        QUuid pendingOpId,
        qint32 pageIdx,
        bool valid,
        DrawableElement element): Response(pendingOpId, pageIdx, valid), _element(element) {}

    DrawableElement element() const {
        return _element;
    }
};

Q_DECLARE_METATYPE(EditItemResponse)
