#pragma once

#include "PageSize.hpp"
#include "PageTheme.hpp"
#include "CursorManager.hpp"

class UiManager {
private:
    static UiManager* _instance;
    /* TODO: popuni vektore velicina i tema u konstruktoru */
    UiManager();
    ~UiManager();

    UiManager(const UiManager& other) = delete;
    UiManager(UiManager&& other) = delete;
    UiManager& operator =(const UiManager& other) = delete;
    UiManager& operator =(UiManager&& other) = delete;

    QVector<PageSize> _pageSizes;
    QVector<PageTheme> _pageThemes;
    CursorManager* _cursorManager;

public:
    static UiManager* instance();

    PageSize defaultSize = PageSize::A4();
    /* TODO: default theme bi mogao da se menja na prethodno izabranu temu.
     * tako kad korisnik promeni na temu B sa teme A, kad napravi novu stranicu umesto
     * da ona ima neku drugu (default) temu, imace temu B */
    PageTheme defaultTheme = PageTheme::EasyReader();

    const QVector<PageSize>& pageSizes() const;
    const QVector<PageTheme>& pageThemes() const;

    void cursorManager(CursorManager* cm);
    CursorManager& cursorManager() const;

    // static ? createCursor()
};
