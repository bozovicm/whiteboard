#include "RectangleDraft.hpp"

#include "RectangleItem.hpp"
#include "DrawableData.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>


#include <QColor>
#include <QRectF>
#include <QPointF>
#include <QStyleOptionGraphicsItem>
#include <QPainter>

// DummyPainter može se koristiti za proveru drawRect ako želiš kasnije
// class DummyPainter : public QPainter {
// public:
//     using QPainter::QPainter;
//     QRectF lastRectDrawn;
//     void drawRect(const QRectF &rect) override {
//         lastRectDrawn = rect;
//     }
// };

TEST_CASE("RectangleItem - testovi", "[RectangleItem]") {


    SECTION("Konstruktor inicijalizuje _data i getData vraća istu vrednost") {
        RectangleData data;
        data.rect = QRectF(0, 0, 10, 20);
        data.strokeColor = Qt::red;
        data.strokeWidth = 3.0;
        data.fillColor = Qt::yellow;

        RectangleItem item(data);
        DrawableData retrieved = item.getData();
        const RectangleData& rData = std::get<RectangleData>(retrieved);

        REQUIRE(rData.rect == data.rect);
        REQUIRE(rData.strokeColor == data.strokeColor);
        REQUIRE(rData.strokeWidth == Catch::Approx(data.strokeWidth));
        REQUIRE(rData.fillColor == data.fillColor);
    }


    SECTION("boundingRect vraća rect sa marginom strokeWidth/2") {
        RectangleData data;
        data.rect = QRectF(10, 20, 30, 40);
        data.strokeWidth = 4.0;

        RectangleItem item(data);
        QRectF bRect = item.boundingRect();

        qreal margin = data.strokeWidth / 2.0;
        REQUIRE(bRect.left() == Catch::Approx(data.rect.left() - margin));
        REQUIRE(bRect.top() == Catch::Approx(data.rect.top() - margin));
        REQUIRE(bRect.right() == Catch::Approx(data.rect.right() + margin));
        REQUIRE(bRect.bottom() == Catch::Approx(data.rect.bottom() + margin));
    }

    SECTION("boundingRect radi i sa 0 debljinom linije") {
        RectangleData data;
        data.rect = QRectF(0, 0, 5, 5);
        data.strokeWidth = 0.0;

        RectangleItem item(data);
        QRectF bRect = item.boundingRect();

        REQUIRE(bRect.left() == Catch::Approx(0.0));
        REQUIRE(bRect.top() == Catch::Approx(0.0));
        REQUIRE(bRect.right() == Catch::Approx(5.0));
        REQUIRE(bRect.bottom() == Catch::Approx(5.0));
    }

    SECTION("boundingRect radi sa negativnim dimenzijama") {
        RectangleData data;
        data.rect = QRectF(10, 10, -9, -5);
        data.strokeWidth = 2.0;

        RectangleItem item(data);
        QRectF bRect = item.boundingRect().normalized();

        REQUIRE(bRect.width() >= 0);
        REQUIRE(bRect.height() >= 0);
    }


    SECTION("sync pravilno ažurira interne podatke kada je prosleđen RectangleData") {
        RectangleData original;
        original.rect = QRectF(0, 0, 10, 10);
        original.strokeColor = Qt::red;
        original.strokeWidth = 2.0;

        RectangleItem item(original);

        RectangleData updated;
        updated.rect = QRectF(5, 5, 20, 20);
        updated.strokeColor = Qt::blue;
        updated.strokeWidth = 4.0;

        item.sync(updated);
        RectangleData synced = std::get<RectangleData>(item.getData());

        REQUIRE(synced.rect == updated.rect);
        REQUIRE(synced.strokeColor == updated.strokeColor);
        REQUIRE(synced.strokeWidth == Catch::Approx(updated.strokeWidth));
    }

    SECTION("sync sa istim podacima ne menja _data") {
        RectangleData data;
        data.rect = QRectF(1, 2, 3, 4);
        data.strokeColor = Qt::black;
        data.strokeWidth = 1.0;

        RectangleItem item(data);
        item.sync(data);

        RectangleData synced = std::get<RectangleData>(item.getData());

        REQUIRE(synced.rect == data.rect);
        REQUIRE(synced.strokeColor == data.strokeColor);
        REQUIRE(synced.strokeWidth == Catch::Approx(data.strokeWidth));
    }



    SECTION("paint ne crashuje") {
        RectangleData data;
        data.rect = QRectF(0,0,10,10);
        data.strokeColor = Qt::red;
        data.strokeWidth = 2.0;

        RectangleItem item(data);

        QPixmap buffer(50,50);
        QPainter painter(&buffer);
        QStyleOptionGraphicsItem option;
        option.state = QStyle::State_Selected;

        REQUIRE_NOTHROW(item.paint(&painter, &option, nullptr));
    }

    SECTION("getDraft vraca RectangleDraft sa istim podacima") {
        RectangleData data;
        data.rect = QRectF(1, 2, 30, 40);
        data.strokeColor = Qt::green;
        data.strokeWidth = 3.0;
        data.fillColor = Qt::yellow;

        RectangleItem item(data);

        DrawableDraft* draftBase = item.getDraft();
        REQUIRE(draftBase != nullptr);

        auto* rectDraft = dynamic_cast<RectangleDraft*>(draftBase);
        REQUIRE(rectDraft != nullptr);

        const RectangleData& draftData = rectDraft->data();

        REQUIRE(draftData.rect == data.rect);
        REQUIRE(draftData.strokeColor == data.strokeColor);
        REQUIRE(draftData.strokeWidth == Catch::Approx(data.strokeWidth));
        REQUIRE(draftData.fillColor == data.fillColor);

        delete draftBase;
    }

}
