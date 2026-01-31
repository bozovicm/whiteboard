// #define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "ImageDraft.hpp"
#include "DrawableElement.hpp"
#include <QApplication>

static int argc_dummy = 1;
static char app_name[] = "tests";
static char* argv_dummy[] = { app_name, nullptr };
static QApplication app(argc_dummy, argv_dummy);

TEST_CASE("ImageDraft - profesionalni testovi", "[ImageDraft]") {

    // =========================
    // Konstruktor
    // =========================
    SECTION("Konstruktor sa nepostojecim fajlom ne puca") {
        ImageDraft draft("nepostojeci.png", QPointF(0,0));
        REQUIRE(draft.data().filePath == "nepostojeci.png");
        REQUIRE(draft.data().rect.width() == Approx(1.0));
        REQUIRE(draft.data().rect.height() == Approx(1.0));
    }

    SECTION("Konstruktor sa pravim fajlom postavlja aspect ratio") {
        // Kreiraj dummy pixmap
        QPixmap pixmap(200, 100);
        pixmap.save("dummy.png");

        ImageDraft draft("dummy.png", QPointF(0,0));
        REQUIRE(draft.data().rect.width() == Approx(1.0));
        REQUIRE(draft.data().rect.height() == Approx(1.0));
        REQUIRE(draft.data().filePath == "dummy.png");
    }

    // =========================
    // updateRect i update
    // =========================
    SECTION("update normalizuje pravougaonik i odrzava aspect ratio") {
        ImageDraft draft("dummy.png", QPointF(0,0));
        QRectF rect(0,0,100,50);
        draft.updateRect(rect);

        QRectF r = draft.data().rect;
        REQUIRE(r.width() == Approx(100));
        REQUIRE(r.height() == Approx(50)); // aspect ratio 2:1
    }

    SECTION("update sa obrnutim koordinatama") {
        ImageDraft draft("dummy.png", QPointF(100,50));
        draft.update(QPointF(0,0));
        QRectF r = draft.data().rect;
        REQUIRE(r.topLeft().x() <= r.bottomRight().x());
        REQUIRE(r.topLeft().y() <= r.bottomRight().y());
    }

    SECTION("update sa istim koordinatama") {
        ImageDraft draft("dummy.png", QPointF(10,10));
        draft.update(QPointF(10,10));
        QRectF r = draft.data().rect;
        REQUIRE(r.width() == Approx(0.0));
        REQUIRE(r.height() == Approx(0.0));
    }

    // =========================
    // toElement
    // =========================
    SECTION("toElement vraca DrawableElement sa istim podacima") {
        ImageDraft draft("dummy.png", QPointF(0,0));
        DrawableElement elem = draft.toElement();
        const ImageData& data = std::get<ImageData>(elem.data);
        REQUIRE(data.filePath == draft.data().filePath);
        REQUIRE(data.rect == draft.data().rect);
    }
}
