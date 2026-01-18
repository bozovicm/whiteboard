#pragma once

#include "mini_window.h"
#include <QLineEdit>
#include <QGridLayout>
#include <QPushButton>
// gotovo
class mini_window_kalkulator : public MiniWindow
{
    Q_OBJECT

public:
    explicit mini_window_kalkulator(QWidget* parent = nullptr,
                                    const QString& tekst = "");
    void setText(const QString& text);   //kao setter

public slots:
    void onButtonClicked();

private:
    // onaj eddit bar gde se pise u kalkulatoru
    QLineEdit* _display;

    // pamti koja operacija je na redu
    QString _pendingOp;
    // pamti koja numericka vrednost je vec uneta
    double _storedValue = 0.0;

    // pomocna funkcija koja kreira dugme jer nije lepo copy pastovati kod
    void createButton(const QString& text, int row, int col,
                      QGridLayout* layout);
    static constexpr int WINDOW_WIDTH = 260;
    static constexpr int WINDOW_HEIGHT = 320;
    static constexpr int WINDOW_MARGIN = 20;
    static constexpr int MESTO_ZA_UNOS_HEIGHT = 40;



};
