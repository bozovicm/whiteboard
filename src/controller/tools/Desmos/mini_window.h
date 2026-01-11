#pragma once

#include <QWidget>
#include <QLabel>
#include <QToolButton>
#include <QPoint>
//gotovo
class MiniWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MiniWindow(QWidget* parent = nullptr,
                        const QString tekst_prozora = "",int prozor_width = 300 , int prozor_height= 300);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent*) override;
    static constexpr int TITLE_HEIGHT = 28;
    static constexpr int ESC_BUTTON_WIDTH = 24;

private:
    QLabel* label;
    QToolButton* closeButton;

    QPoint _dragStartPos;
    bool _dragging = false;



};
