#include "mini_window.h"
#include <QMouseEvent>
#include <QPainter>
#include <QLabel>
// gotovo
MiniWindow::MiniWindow(QWidget* parent, QString tekst_prozora,int prozor_width , int prozor_height)
    : QWidget(parent)
{
    setFixedSize(prozor_width, prozor_height);
    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet(R"(
    MiniWindow {
        background-color: #1e1e1e;
        border: 3px solid #555;
        border-radius: 4px;
    }
)");

    label = new QLabel(tekst_prozora, this);
    label->move(12, 0);
    label->setStyleSheet("color: white; font-weight: bold;");

    // Podesava estatiku butona
    closeButton = new QToolButton(this);
    closeButton->setText("✕");
    closeButton->setCursor(Qt::PointingHandCursor);
    closeButton->setGeometry(width() - ESC_BUTTON_WIDTH - 4, 4, ESC_BUTTON_WIDTH, ESC_BUTTON_WIDTH);
    closeButton->setStyleSheet(R"(
        QToolButton {
            background: transparent;
            color: white;
            font-weight: bold;
            border: none;
        }
        QToolButton:hover {
            background: #e81123;
            border-radius: 4px;
        }
    )");
    // povezujemo dugme close da gasi ovaj vidzet
    connect(closeButton, &QToolButton::clicked, this, &QWidget::close);
}


void MiniWindow::paintEvent(QPaintEvent*)
{
    // poziva se svaki put kad se renderuje vidget i adekvatno dodeljuje bar
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // boja unutrasnjeg bara
    p.setBrush(QColor("#2d7cff"));
    // bez pena da ne bi bilo ivice
    p.setPen(Qt::NoPen);
    //
    p.drawRoundedRect(
        QRect(0, 0, width(), TITLE_HEIGHT),
        6, 6
        );
}

void MiniWindow::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton &&
        event->pos().y() <= TITLE_HEIGHT)
    {
        _dragging = true;
        _dragStartPos = event->pos();
    }
}

void MiniWindow::mouseMoveEvent(QMouseEvent* event)
{
    if (_dragging) {
        move(pos() + (event->pos() - _dragStartPos));
    }
}

void MiniWindow::mouseReleaseEvent(QMouseEvent*)
{
    _dragging = false;
}
