#pragma once

#include "PageSize.hpp"
#include "PageTheme.hpp"

class UiManager {
private:
    static UiManager* instance;
    /* TODO: popuni vektore velicina i tema u konstruktoru */
    UiManager();
    ~UiManager() = default;

    UiManager(const UiManager& other) = delete;
    UiManager(UiManager&& other) = delete;
    UiManager& operator =(const UiManager& other) = delete;
    UiManager& operator =(UiManager&& other) = delete;

    QVector<PageSize> _pageSizes;
    QVector<PageTheme> _pageThemes;

public:
    static UiManager* instance();

    const QVector<PageSize>& pageSizes() const;
    const QVector<PageTheme>& pageThemes() const;

    // static ? createCursor()
};
