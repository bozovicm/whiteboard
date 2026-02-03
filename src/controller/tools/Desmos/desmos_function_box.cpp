#include "desmos_function_box.h"
#include <QHBoxLayout>
#include <QColorDialog>
#include "parser.h"
#include "lexer.h"

desmos_function_box::desmos_function_box(QWidget* parent)
    : QWidget(parent), _color(Qt::blue)
{
    StartniCvorFormule =  new Cvor(NonTerminal::PARSE_ERROR);
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(5);

    // Function input
    _lineEdit = new QLineEdit(this);
    _lineEdit->setFixedHeight(50);
    QFont font = _lineEdit->font();
    font.setPointSize(17);
    _lineEdit->setPlaceholderText("f(x) = ...");
    layout->addWidget(_lineEdit);



    // Color picker button
    _colorButton = new QPushButton(this);
    _colorButton->setFixedSize(28, 28);
    _colorButton->setStyleSheet(QString("background-color: %1").arg(_color.name()));
    layout->addWidget(_colorButton);

    connect(_colorButton, &QPushButton::clicked,
            this, &desmos_function_box::onPickColor);

    connect(_lineEdit, &QLineEdit::editingFinished,
            this, &desmos_function_box::onFormulaEdited);

}

void desmos_function_box::onFormulaEdited()
{
    lexer l = lexer();
    parser p = parser();
    std::vector<token> teokenizovanString = l.tokenizeString( _lineEdit->text().toStdString());
    Cvor::deleteCvorTree(StartniCvorFormule);
    StartniCvorFormule = p.parse_tokens(teokenizovanString);
    if(StartniCvorFormule->neTerminal == NonTerminal::PARSE_ERROR)
    {
        _lineEdit->setStyleSheet(
            "QLineEdit { background-color: #3b1f1f; color: #ff6b6b; border: 1px solid #ff6b6b; }"
            );
        _lineEdit->setText("parse error");
    }else{
        _lineEdit->setStyleSheet("");
        emit requestRedraw();  // triggers redraw

    }
}

void desmos_function_box::onPickColor()
{
    QColor newColor = QColorDialog::getColor(
        _color,
        this,
        "Pick a line color",
        QColorDialog::DontUseNativeDialog
        );
    if (newColor.isValid()) {
        _color = newColor;
        _colorButton->setStyleSheet(QString("background-color: %1").arg(_color.name()));
        emit colorChanged(_color);
        emit requestRedraw();  // triggers redraw

    }

}
