#include "Export.hpp"

#include <QFileDialog>
#include <QWidget>

#include <QPdfWriter>
#include <QPainter>
//SVGGGGGGGGGGGGGGGG  .TXT
//#include <QSvgGenerator>

Export::Export(QObject* parent)
    : QObject(parent)
{
}

void Export::exportPdf(QGraphicsScene* scene) {
    if (!scene) return;

    QWidget* parentWidget = qobject_cast<QWidget*>(parent());

    QString filePath = QFileDialog::getSaveFileName(
        parentWidget,
        "Save PDF",
        "",
        "PDF Files (*.pdf)",
        nullptr,
        QFileDialog::DontUseNativeDialog
        );

    if (filePath.isEmpty())
        return;

    exportToPdf(scene, filePath);
}

// void Export::exportSvg(QGraphicsScene* scene) {
//     if (!scene) return;

//     QWidget* parentWidget = qobject_cast<QWidget*>(parent());

//     QString filePath = QFileDialog::getSaveFileName(
//         parentWidget,
//         "Save SVG",
//         "",
//         "SVG Files (*.svg)"
//         );

//     if (filePath.isEmpty())
//         return;

//     exportToSvg(scene, filePath);
// }


void Export::exportToPdf(QGraphicsScene* scene, const QString& filePath) {
    if (!scene) return;

    QPdfWriter writer(filePath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setResolution(300); // visoka rezolucija

    QPainter painter(&writer);
    scene->render(&painter);
    painter.end();
}

 //void Export::exportToSvg(QGraphicsScene* scene, const QString& filePath) {
//     if (!scene) return;

//     QSvgGenerator generator;
//     generator.setFileName(filePath);
//     generator.setSize(scene->sceneRect().size().toSize());
//     generator.setViewBox(scene->sceneRect());
//     generator.setTitle("Whiteboard Export");
//     generator.setDescription("Exported from Whiteboard App");

//     QPainter painter(&generator);
//     scene->render(&painter);
//     painter.end();
 //}
