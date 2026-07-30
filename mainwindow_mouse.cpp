#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QInputDialog>
#include <cmath>
#include "Rectangle.h"
#include "Circle.h"
#include "Polyline.h"
#include "Line.h"
#include "Hexagon.h"
#include "Text.h"
void MainWindow::handleMousePress(QPointF pos)
{
    lastDrawPos = pos;
    if (currentMode == MODE_TEXT) {
        bool ok = true;
        QString text = QInputDialog::getText(this, "Text Tool", "Enter text:", QLineEdit::Normal, "", &ok);
        if (ok && !text.isEmpty()) {
            auto textObj = std::make_shared<Text>(0, Qt::transparent, theme, pos.x(), pos.y(), text.toStdString(), 20.0);
            diagram.objects.push_back(textObj);
            QGraphicsItem* item = textObj->getGraphicsItem();
            item->setFlag(QGraphicsItem::ItemIsMovable, false);
            ui->graphicsView->scene()->addItem(item);
            activeObject = textObj;
            ui->btnSelect->click();
            saveUndoState();
        }
        return;
    }
    if (currentMode == MODE_SELECT) {
        activeObject = nullptr;
        ui->graphicsView->scene()->clearSelection();
        for (int i = diagram.objects.size() - 1; i >= 0; i--) {
            auto obj = diagram.objects[i];
            if (obj->contains(pos.x(), pos.y())) {
                activeObject = obj;
                if (obj->m_item) obj->m_item->setSelected(true);
                ui->sliderScale->blockSignals(true);
                ui->sliderScale->setValue(100);
                ui->sliderScale->blockSignals(false);
                m_lastScaleValue = 100;
                ui->sliderStroke->blockSignals(true);
                ui->sliderStroke->setValue(100);
                ui->sliderStroke->blockSignals(false);
                m_lastStrokeScale = 100;
                return;
            }
        }
        return;
    }
    if (currentMode == MODE_LINE) {
        auto line = std::make_shared<Line>(5.0, theme, pos.x(), pos.y(), pos.x(), pos.y());
        currentLine = line;
        activeObject = line;
    }
    else if (currentMode == MODE_RECT) {
        auto rect = std::make_shared<Rectangle>(3.0, theme, Qt::transparent, pos.x(), pos.y(), 0, 0);
        currentRect = rect;
        activeObject = rect;
    }
    else if (currentMode == MODE_CIRCLE) {
        auto circ = std::make_shared<Circle>(3.0, theme, Qt::transparent, pos.x(), pos.y(), 0);
        currentCircle = circ;
        activeObject = circ;
    }
    else if (currentMode == MODE_HEXAGON) {
        auto hex = std::make_shared<Hexagon>(3.0, theme, Qt::transparent, pos.x(), pos.y(), 0);
        currentHex = hex;
        activeObject = hex;
    }
    else if (currentMode == MODE_FREEHAND) {
        currentPolyline = std::make_shared<Polyline>(2.0, theme, Qt::transparent);
        currentPolyline->addPoint(pos.x(), pos.y());
        activeObject = currentPolyline;
    }
    if (activeObject) {
        QGraphicsItem* item = activeObject->getGraphicsItem();
        item->setFlag(QGraphicsItem::ItemIsMovable, false);
        ui->graphicsView->scene()->addItem(item);
    }
}
void MainWindow::handleMouseDrag(QPointF pos)
{
    if (!activeObject) return;
    if (currentMode == MODE_SELECT) {
        double dx = pos.x() - lastDrawPos.x();
        double dy = pos.y() - lastDrawPos.y();
        activeObject->translate(dx, dy);
        activeObject->updateGraphics(activeObject->m_item);
        lastDrawPos = pos;
        return;
    }
    if (currentMode == MODE_LINE && currentLine) {
        currentLine->setEndPoint(pos.x(), pos.y());
        currentLine->updateGraphics(currentLine->m_item);
    }
    else if (currentMode == MODE_RECT && currentRect) {
        double w = std::abs(pos.x() - lastDrawPos.x());
        double h = std::abs(pos.y() - lastDrawPos.y());
        double x = std::min(pos.x(), lastDrawPos.x());
        double y = std::min(pos.y(), lastDrawPos.y());
        currentRect->setRect(x, y, w, h);
        currentRect->updateGraphics(currentRect->m_item);
    }
    else if (currentMode == MODE_CIRCLE && currentCircle) {
        double r = std::hypot(pos.x() - lastDrawPos.x(), pos.y() - lastDrawPos.y());
        currentCircle->setRadius(r);
        currentCircle->updateGraphics(currentCircle->m_item);
    }
    else if (currentMode == MODE_HEXAGON && currentHex) {
        double r = std::hypot(pos.x() - lastDrawPos.x(), pos.y() - lastDrawPos.y());
        currentHex->setRadius(r);
        currentHex->updateGraphics(currentHex->m_item);
    }
    else if (currentMode == MODE_FREEHAND && currentPolyline) {
        currentPolyline->addPoint(pos.x(), pos.y());
        currentPolyline->updateGraphics(currentPolyline->m_item);
        lastDrawPos = pos;
    }
}

void MainWindow::handleMouseRelease(QPointF pos)
{
    if (currentMode == MODE_SELECT) {
        if (activeObject) saveUndoState();
        return;
    }
    if (activeObject) {
        diagram.objects.push_back(activeObject);
        if (activeObject->m_item) activeObject->m_item->setSelected(true);
        saveUndoState();
    }
    currentLine = nullptr;
    currentRect = nullptr;
    currentCircle = nullptr;
    currentHex = nullptr;
    currentPolyline = nullptr;
}
