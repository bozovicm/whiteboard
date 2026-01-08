#include "Response.hpp"
#include "DrawableElement.hpp"

class AddItemResponse: public Response {
private:
    DrawableElement _element;

public:
    AddItemResponse(
        QUuid pendingOpId,
        qint32 pageIdx,
        bool valid,
        DrawableElement element): Response(pendingOpId, pageIdx, valid) {
        _element = element;
    }

    DrawableElement element() const {
        return _element;
    }
};
