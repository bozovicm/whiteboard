#pragma once

#include <QMetaType>
#include "Response.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"

class AddPageResponse: public Response {
public:
    PageSize size;
    PageTheme theme;

    AddPageResponse()
        : Response(QUuid(), -1, false), size(PageSize::A4()), theme(PageTheme::EasyReader()) {}

    AddPageResponse(QUuid pendingOpId, qint32 pageIdx, bool valid,
                    PageSize size = PageSize::A4(),
                    PageTheme theme = PageTheme::EasyReader())
        : Response(pendingOpId, pageIdx, valid), size(size), theme(theme) {}

};

Q_DECLARE_METATYPE(AddPageResponse)
