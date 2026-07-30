#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "canvasview.h"
#include "Rectangle.h"
void MainWindow::on_btnSelect_clicked() {
    currentMode = MODE_SELECT;
    ui->graphicsView->setCursor(Qt::ArrowCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = false;
}
void MainWindow::on_btnAddRect_clicked() {
    currentMode = MODE_RECT;
    ui->graphicsView->setCursor(Qt::CrossCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = true;
}
void MainWindow::on_btnAddCircle_clicked() {
    currentMode = MODE_CIRCLE;
    ui->graphicsView->setCursor(Qt::CrossCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = true;
}
void MainWindow::on_btnAddHexagon_clicked() {
    currentMode = MODE_HEXAGON;
    ui->graphicsView->setCursor(Qt::CrossCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = true;
}
void MainWindow::on_btnAddLine_clicked() {
    currentMode = MODE_LINE;
    ui->graphicsView->setCursor(Qt::CrossCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = true;
}
void MainWindow::on_btnFreehand_clicked() {
    currentMode = MODE_FREEHAND;
    ui->graphicsView->setCursor(Qt::CrossCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = true;
}
void MainWindow::on_btnAddText_clicked() {
    currentMode = MODE_TEXT;
    ui->graphicsView->setCursor(Qt::IBeamCursor);
    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) view->isDrawingMode = true;
}
void MainWindow::on_sliderScale_valueChanged(int value)
{
    if (!activeObject) return;
    if (m_lastScaleValue == 0) m_lastScaleValue = 1;
    double factor = (double)value / (double)m_lastScaleValue;
    activeObject->scale(factor);
    activeObject->updateGraphics(activeObject->m_item);
    m_lastScaleValue = value;
}
void MainWindow::on_sliderStroke_valueChanged(int value)
{
    if (!activeObject) return;
    if (m_lastStrokeScale == 0) m_lastStrokeScale = 1;
    double factor = (double)value / (double)m_lastStrokeScale;
    activeObject->stroke_width *= factor;
    if (activeObject->stroke_width < 1) activeObject->stroke_width = 1;
    activeObject->updateGraphics(activeObject->m_item);
    m_lastStrokeScale = value;
}
void MainWindow::on_sliderReleased()
{
    ui->sliderScale->blockSignals(true);
    ui->sliderScale->setValue(100);
    m_lastScaleValue = 100;
    ui->sliderScale->blockSignals(false);
}
void MainWindow::on_sliderStroke_sliderReleased()
{
    ui->sliderStroke->blockSignals(true);
    ui->sliderStroke->setValue(100);
    m_lastStrokeScale = 100;
    ui->sliderStroke->blockSignals(false);
}
void MainWindow::on_sliderRadius_valueChanged(int value)
{
    if (!activeObject) return;
    auto rect = std::dynamic_pointer_cast<Rectangle>(activeObject);
    if (rect) {
        rect->setCornerRadius((double)value);
    }
}
