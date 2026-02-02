#include "CursorManager.hpp"
#include "ToolManager.hpp"
#include "StrokeTool.hpp"
#include "LineTool.hpp"
#include "MarkerTool.hpp"
#include "ImageTool.hpp"
#include "RectangleTool.hpp"
#include "EraserTool.hpp"
#include "EditTool.hpp"
#include "MoveTool.hpp"
#include "View.hpp"

#include <QDebug>
#include <QtSvg/QSvgRenderer>

CursorManager::CursorManager(View* target): _target(target) {
    auto* tm = ToolManager::instance();
    connect(tm, &ToolManager::toolChanged, this, &CursorManager::updateCursor);
    connect(tm, &ToolManager::thicknessChanged, this, &CursorManager::updateCursor);
    connect(tm, &ToolManager::colorChanged, this, &CursorManager::updateCursor);
    connect(_target, &View::sendUpdateCursorThickness, this, &CursorManager::updateCursor);

    updateCursor();
}

CursorManager::~CursorManager() {
    auto* tm = ToolManager::instance();
    disconnect(tm, &ToolManager::toolChanged, this, &CursorManager::updateCursor);
    disconnect(tm, &ToolManager::thicknessChanged, this, &CursorManager::updateCursor);
    disconnect(tm, &ToolManager::colorChanged, this, &CursorManager::updateCursor);
    disconnect(_target, &View::sendUpdateCursorThickness, this, &CursorManager::updateCursor);
}

void CursorManager::updateCursor() {
    auto* tm = ToolManager::instance();
    auto* _tool = &tm->activeTool();

    if (dynamic_cast<StrokeTool *>(_tool)
        || dynamic_cast<LineTool *>(_tool)
        || dynamic_cast<MarkerTool *>(_tool)) {
        auto thickness = tm->lineThickness() * _target->transform().m11();
        auto color = tm->lineColor();

        const QString key = QString("stroke_%1_%2")
            .arg(thickness)
            .arg(color.name());

        if (!_cache.contains(key))
            _cache.insert(key, createStrokeCursor(thickness, color));

        _target->setCursor(_cache.value(key));
    }
    else if (dynamic_cast<RectangleTool *>(_tool)) {
        _target->setCursor(createOverlayCursor(":/cursors/rectangle.svg"));
    }
    else if (dynamic_cast<EraserTool *>(_tool)) {
        _target->setCursor(createOverlayCursor(":/cursors/eraser.svg"));
    }
    else if (dynamic_cast<ImageTool *>(_tool)) {
        _target->setCursor(createOverlayCursor(":/cursors/image.svg"));
    }
    else if (dynamic_cast<EditTool *>(_tool)) {
        _target->setCursor(createOverlayCursor(":/cursors/resize.svg"));
    }
    else if (dynamic_cast<MoveTool *>(_tool)) {
        _target->setCursor(createOverlayCursor(":/cursors/move.svg"));
    }
    else if (dynamic_cast<LineTool *>(_tool)) {
        _target->setCursor(createOverlayCursor(":/cursors/line.svg"));
    }
    else {
        _target->setCursor(createArrowCursor());
    }
}

QCursor CursorManager::createStrokeCursor(int thickness, const QColor &color) {
    const int diameter = thickness;
    const int padding = 4;
    const int size = diameter + padding * 2;

    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor fill = color;
    fill.setAlpha(160);
    auto* tm = ToolManager::instance();
    QPen pen = QPen();
    if (tm->lineColor().lightnessF() > .5)
        pen.setColor(Qt::black);
    else
        pen.setColor(Qt::white);
    pen.setWidth(1);

    painter.setPen(pen);
    painter.setBrush(fill);

    painter.drawEllipse(
        padding,
        padding,
        diameter,
        diameter
        );

    const QPoint hotspot(size / 2, size / 2);
    return QCursor(pixmap, hotspot.x(), hotspot.y());
}

QCursor CursorManager::createOverlayCursor(const QString& svgPath)
{
    constexpr int cursorSize  = 24;
    constexpr int overlaySize = 12;

    QPixmap arrowPixmap = renderSvgToPixmap(":/cursors/cursor.svg", cursorSize, cursorSize);
    QPixmap overlayPixmap = renderSvgToPixmap(svgPath, overlaySize, overlaySize);

    const int width  = cursorSize + overlaySize;
    const int height = width;

    QPixmap composite(width, height);
    composite.fill(Qt::transparent);

    QPainter painter(&composite);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.drawPixmap(0, 0, arrowPixmap);
    painter.drawPixmap(cursorSize - 4, 0, overlayPixmap);
    painter.end();

    return QCursor(composite, 0, 0);
}

QCursor CursorManager::createArrowCursor() {
    constexpr int cursorSize = 24;

    QPixmap arrowPixmap = renderSvgToPixmap(":/cursors/cursor.svg", cursorSize, cursorSize);

    return QCursor(arrowPixmap, 0, 0);
}

QPixmap CursorManager::renderSvgToPixmap(const QString& svgPath, int width, int height) {
    QPixmap pixmap(width, height);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QSvgRenderer svg(svgPath);
    svg.render(&painter, QRect(0, 0, width, height));

    return pixmap;
}
