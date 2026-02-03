#pragma once

#include <QMetaType>
#include "Response.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"

class EditPageResponse: public Response {
public:
    PageSize size;
    PageTheme theme;

    EditPageResponse()
        : Response(QUuid(), -1, false), size(PageSize::A4()), theme(PageTheme::EasyReader()) {}
    EditPageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid, PageSize size, PageTheme theme)
        : Response(pendingOpId, pageIdx, valid), size(size), theme(theme) {}
};

Q_DECLARE_METATYPE(EditPageResponse)
