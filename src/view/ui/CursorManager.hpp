#pragma once

#include <QObject>
#include <QCursor>
#include <QHash>

class View;

class CursorManager: public QObject {
    Q_OBJECT
private:
    View* _target;

    QCursor createStrokeCursor(int thickness, const QColor& color);
    QCursor createOverlayCursor(const QString& svgPath);
    QCursor createArrowCursor();
    QPixmap renderSvgToPixmap(const QString& svgPath, int width, int height);

    QHash<QString, QCursor> _cache;

private slots:
    void updateCursor();

public:
    explicit CursorManager(View* target);
    ~CursorManager();
};
