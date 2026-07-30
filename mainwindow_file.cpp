#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "SVGParser.h"
#include "SVGWriter.h"
#include <QFileDialog>
#include <QMessageBox>

void MainWindow::on_btnClose_clicked() {
    if (isModified) {
        auto reply = QMessageBox::question(this, "Exit", "Save changes?", QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel);
        if (reply == QMessageBox::Save) on_btnSave_clicked();
        else if (reply == QMessageBox::Cancel) return;
    }
    this->close();
}

void MainWindow::on_btnNew_clicked()
{
    if (isModified && !diagram.objects.empty()) {
        auto reply = QMessageBox::question(this, "New File", "Do you want to save?",
                                           QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (reply == QMessageBox::Save) on_btnSave_clicked();
        else if (reply == QMessageBox::Cancel) return;
    }

    diagram.objects.clear();
    ui->graphicsView->scene()->clear();
    activeObject = nullptr;
    currentFilePath = "";
    undoStack = std::stack<std::string>();
    redoStack = std::stack<std::string>();
    clipboardSVG.clear();
    isModified = false;
}

void MainWindow::on_btnOpen_clicked()
{
    if (isModified) {
        auto reply = QMessageBox::warning(this, "Unsaved Changes", "Save changes?",
                                          QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (reply == QMessageBox::Save) on_btnSave_clicked();
        else if (reply == QMessageBox::Cancel) return;
    }

    QString fileName = QFileDialog::getOpenFileName(this, "Open SVG", "", "SVG Files (*.svg)");
    if (fileName.isEmpty()) return;

    currentFilePath = fileName.toStdString();
    diagram.objects.clear();
    ui->graphicsView->scene()->clear();
    activeObject = nullptr;

    SVGParser::loadSVG(fileName.toStdString(), diagram);

    for (const auto& obj : diagram.objects) {
        if (obj) {
            QGraphicsItem* item = obj->getGraphicsItem();
            if (item) {
                item->setFlag(QGraphicsItem::ItemIsMovable, false);
                ui->graphicsView->scene()->addItem(item);
            }
        }
    }
    clipboardSVG.clear();
    isModified = false;
}

void MainWindow::on_btnSave_clicked()
{
    if (currentFilePath.empty()) {
        on_btnSaveAs_clicked();
        return;
    }
    SVGWriter::saveSVG(currentFilePath, diagram);
    QMessageBox::information(this, "Saved", "File saved!");
    isModified = false;
}

void MainWindow::on_btnSaveAs_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save As", "", "SVG Files (*.svg)");
    if (fileName.isEmpty()) return;

    currentFilePath = fileName.toStdString();
    SVGWriter::saveSVG(currentFilePath, diagram);
    QMessageBox::information(this, "Saved", "File saved!");
    isModified = false;
}
