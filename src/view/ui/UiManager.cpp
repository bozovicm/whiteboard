#include "UiManager.hpp"

UiManager::UiManager() {
    _pageSizes = {
        PageSize::A4(),
        PageSize::Infinite()
    };
    _pageThemes = {
        PageTheme::Light(),
        PageTheme::Dark(),
        PageTheme::EasyReader()
    };
}

const QVector<PageSize>& UiManager::pageSizes() const {
    return _pageSizes;
}
const QVector<PageTheme>& UiManager::pageThemes() const {
    return _pageThemes;
}
