#include "ToolManager.hpp"
#include "Tool.hpp"

/**
 * @brief Koordinise funkcionisanje, prati trenutni tool.
 * Singleton da sve komponente interaguju sa istim tool-stateom.
 * @todo default aktivan tool kada se implementira neki.
 */

ToolManager* ToolManager::_instance = nullptr;
ToolManager::ToolManager()
    : _activeTool(nullptr) {}
    
ToolManager* ToolManager::instance() {
    if (_instance == nullptr) {
        _instance = new ToolManager();
    }

    return _instance;
}

Tool& ToolManager::activeTool() const {
    return *_activeTool;
}

void ToolManager::activeTool(Tool* tool) {
	if (_activeTool != nullptr) {
        delete _activeTool; 
    }
    _activeTool = tool;
    emit toolChanged();
}

QColor ToolManager::lineColor() const {
    return _lineColor;
}
void ToolManager::lineColor(const QColor& color) {
    _lineColor = color;
    emit colorChanged();
}

qreal ToolManager::lineThickness() const {
    return _lineThickness;
}
void ToolManager::lineThickness(qreal thickness) {
    _lineThickness = thickness;
    emit thicknessChanged();
}
int ToolManager::polygonSides() const {
    return _polygonSides;
}
void ToolManager::polygonSides(int numberOfSides) {
    _polygonSides = numberOfSides;
}
