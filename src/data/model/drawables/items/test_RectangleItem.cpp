//#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "RectangleItem.hpp"
#include "DrawableData.hpp"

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

TEST_CASE("RectangleItem - profesionalni testovi", "[RectangleItem]") {

    // =========================
    // Konstruktor + getData
    // =========================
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
        REQUIRE(rData.strokeWidth == Approx(data.strokeWidth));
        REQUIRE(rData.fillColor == data.fillColor);
    }

    // =========================
    // boundingRect
    // =========================
    SECTION("boundingRect vraća rect sa marginom strokeWidth/2") {
        RectangleData data;
        data.rect = QRectF(10, 20, 30, 40);
        data.strokeWidth = 4.0;

        RectangleItem item(data);
        QRectF bRect = item.boundingRect();

        qreal margin = data.strokeWidth / 2.0;
        REQUIRE(bRect.left() == Approx(data.rect.left() - margin));
        REQUIRE(bRect.top() == Approx(data.rect.top() - margin));
        REQUIRE(bRect.right() == Approx(data.rect.right() + margin));
        REQUIRE(bRect.bottom() == Approx(data.rect.bottom() + margin));
    }

    SECTION("boundingRect radi i sa 0 debljinom linije") {
        RectangleData data;
        data.rect = QRectF(0, 0, 5, 5);
        data.strokeWidth = 0.0;

        RectangleItem item(data);
        QRectF bRect = item.boundingRect();

        REQUIRE(bRect.left() == Approx(0.0));
        REQUIRE(bRect.top() == Approx(0.0));
        REQUIRE(bRect.right() == Approx(5.0));
        REQUIRE(bRect.bottom() == Approx(5.0));
    }

    SECTION("boundingRect radi sa negativnim dimenzijama") {
        RectangleData data;
        data.rect = QRectF(10, 10, -9, -5); // negativne dimenzije
        data.strokeWidth = 2.0;

        RectangleItem item(data);
        QRectF bRect = item.boundingRect().normalized(); // normalizuj pre provere

        REQUIRE(bRect.width() >= 0);
        REQUIRE(bRect.height() >= 0);
    }

    // =========================
    // sync
    // =========================
    SECTION("sync pravilno menja _data kada prosledjen DrawableData") {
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
        REQUIRE(synced.strokeWidth == Approx(updated.strokeWidth));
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
        REQUIRE(synced.strokeWidth == Approx(data.strokeWidth));
    }

    // SECTION("sync sa pogresnim tipom DrawableData ne menja stanje") {
    //     RectangleData original;
    //     original.rect = QRectF(0, 0, 10, 10);

    //     RectangleItem item(original);

    //     // kreiraj neki drugi tip
    //     StrokeData wrong;
    //     wrong.width = 3;
    //     wrong.color = Qt::green;

    //     // sync treba da ignoriše pogrešan tip i ne crashuje
    //     REQUIRE_NOTHROW(item.sync(wrong));

    //     RectangleData result = std::get<RectangleData>(item.getData());
    //     REQUIRE(result.rect == original.rect);
    // }

    // =========================
    // paint
    // =========================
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
}
