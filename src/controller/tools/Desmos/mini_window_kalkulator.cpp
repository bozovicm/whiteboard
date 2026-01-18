#include "mini_window_kalkulator.h"
#include <QVBoxLayout>
//gotovo
mini_window_kalkulator::mini_window_kalkulator(QWidget* parent, const QString& tekst)
    : MiniWindow(parent, tekst)
{
    setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    // content je obloga za dugmice ako dodam nesto kasnije
    QWidget* content = new QWidget(this);
    content->setGeometry(WINDOW_MARGIN/2, TITLE_HEIGHT + 2 , WINDOW_WIDTH-WINDOW_MARGIN, WINDOW_HEIGHT- TITLE_HEIGHT - WINDOW_MARGIN);

    // sadrzi box gde su onaj box za input i dugmici
    QVBoxLayout* mainLayout = new QVBoxLayout(content);

    // Podesavamo gde ce
    _display = new QLineEdit;
    // Nije moguce rucno promeniti na kursor
    _display->setReadOnly(true);
    _display->setAlignment(Qt::AlignRight);
    _display->setText("");
    // QVBoxLayout automatski odredjuje width
    _display->setFixedHeight(MESTO_ZA_UNOS_HEIGHT);

    mainLayout->addWidget(_display);

    // dodajemo grid kao drugi koji cemo sami da popunjavamo
    QGridLayout* grid = new QGridLayout;
    mainLayout->addLayout(grid);

    // Numbers
    QString nums[10] = { "7","8","9","4","5","6","1","2","3","0" };
    int pos = 0;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            createButton(nums[pos++], r, c, grid);

    createButton("0", 3, 0, grid);
    createButton("C", 3, 1, grid);
    createButton("=", 3, 2, grid);

    // Operators
    createButton("+", 0, 3, grid);
    createButton("-", 1, 3, grid);
    createButton("*", 2, 3, grid);
    createButton("/", 3, 3, grid);
}
void mini_window_kalkulator::createButton(const QString& text,
                                          int row, int col,
                                          QGridLayout* layout)
{
    QPushButton* btn = new QPushButton(text);
    btn->setFixedSize(50, 40);

    connect(btn, &QPushButton::clicked,
            this, &mini_window_kalkulator::onButtonClicked);

    layout->addWidget(btn, row, col);
}

void mini_window_kalkulator::onButtonClicked()
{
    // na klik bilo kog dugmeta mi dobijamo info o tome koje dugme je ispalilo signal
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString t = btn->text();

    if (t == "C") {
        _display->clear();
        _storedValue = 0;
        _pendingOp.clear();
        return;
    }

    if (t == "=") {
        double current = _display->text().toDouble();
        if (_pendingOp == "+") _storedValue += current;
        if (_pendingOp == "-") _storedValue -= current;
        if (_pendingOp == "*") _storedValue *= current;
        if (_pendingOp == "/") _storedValue /= current;

        _display->setText(QString::number(_storedValue));
        _pendingOp.clear();
        return;
    }

    if (t == "+" || t == "-" || t == "*" || t == "/") {
        _storedValue = _display->text().toDouble();
        _pendingOp = t;
        _display->clear();
        return;
    }

    // Ako nije nista od navedenog onda je samo prosirivanje broja
    _display->setText(_display->text() + t);
}

void mini_window_kalkulator::setText(const QString& text)
{
    _display->setText(text);
}

