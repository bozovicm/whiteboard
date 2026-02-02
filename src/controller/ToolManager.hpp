#pragma once

#include <QColor>
#include <QObject>

class Tool;

/**
 * @brief Čuva trenutno aktivni alat (tool).
 * * Singleton klasa koja referencira aktivan alat i osigurava 
 * da postoji samo jedna instanca menadžera u sistemu.
 * * @todo Implementirati čuvanje zajedničkih parametara za srodne alate.
 */

class ToolManager: public QObject {
    Q_OBJECT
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
    QColor lineColor() const;
    void lineColor(const QColor& color);

    qreal lineThickness() const;
    void lineThickness(qreal thickness);

signals:
    void toolChanged();
    void thicknessChanged();
    void colorChanged();
    int polygonSides() const { return _polygonSides; }
    void polygonSides(int numberOfSides) {_polygonSides = numberOfSides; }
};
