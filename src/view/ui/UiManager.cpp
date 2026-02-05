#include "UiManager.hpp"

UiManager* UiManager::_instance = nullptr;

UiManager::UiManager() {
    _pageSizes = {
        PageSize::A4(),
        PageSize::A5(),
        PageSize::A3()
    };
    _pageThemes = {
        PageTheme::Light(),
        PageTheme::Dark(),
        PageTheme::EasyReader()
    };
}

UiManager::~UiManager() {
    if (_cursorManager)
        delete _cursorManager;
}

UiManager* UiManager::instance() {
    if (_instance == nullptr)
        _instance = new UiManager();
    return _instance;
}

const QVector<PageSize>& UiManager::pageSizes() const {
    return _pageSizes;
}
const QVector<PageTheme>& UiManager::pageThemes() const {
    return _pageThemes;
}

void UiManager::cursorManager(CursorManager *cm) {
    _cursorManager = cm;
}
CursorManager& UiManager::cursorManager() const {
    return *_cursorManager;
}
