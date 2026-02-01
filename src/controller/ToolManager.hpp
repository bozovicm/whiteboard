#pragma once
#include <QColor>
class Tool;

/**
 * @brief Čuva trenutno aktivni alat (tool).
 * * Singleton klasa koja referencira aktivan alat i osigurava 
 * da postoji samo jedna instanca menadžera u sistemu.
 * * @todo Implementirati čuvanje zajedničkih parametara za srodne alate.
 */

class ToolManager {
    private:
        static ToolManager* _instance;
        ToolManager();
        ~ToolManager() = default;
        Tool* _activeTool;
        QColor _lineColor = Qt::black;
        qreal _lineThickness = 2.0;
        int _polygonSides = 6;

    public:
        static ToolManager* instance();
        ToolManager(const ToolManager& other) = delete;
        ToolManager(ToolManager&& other) = delete;
        ToolManager& operator = (const ToolManager& other) = delete;
        ToolManager& operator = (ToolManager&& other) = delete;

        Tool& activeTool() const;
        void activeTool(Tool* tool);
        // toolovi koji koriste ignorisu ove parametre
        QColor lineColor() const { return _lineColor; }
        void lineColor(const QColor& color) { _lineColor = color; } 
        qreal lineThickness() const { return _lineThickness; }
        void lineThickness(qreal thickness) { _lineThickness = thickness; }
        int polygonSides() const { return _polygonSides; } 
        void polygonSides(int numberOfSides) {_polygonSides = numberOfSides; }
};
