#include "Export.hpp"
#include "Exporter.hpp"

#include <QFileDialog>
#include <QWidget>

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
        "PDF Files (*.pdf)"
        );

    if (filePath.isEmpty())
        return;

    Exporter::exportToPdf(scene, filePath);
}

void Export::exportSvg(QGraphicsScene* scene) {
    if (!scene) return;

    QWidget* parentWidget = qobject_cast<QWidget*>(parent());

    QString filePath = QFileDialog::getSaveFileName(
        parentWidget,
        "Save SVG",
        "",
        "SVG Files (*.svg)"
        );

    if (filePath.isEmpty())
        return;

    Exporter::exportToSvg(scene, filePath);
}
