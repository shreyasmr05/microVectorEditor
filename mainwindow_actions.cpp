#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "SVGParser.h"
#include <sstream>


void MainWindow::saveUndoState() {
    while (!redoStack.empty()) redoStack.pop();
    std::stringstream ss;
    ss << "<svg width=\"" << diagram.getWidth() << "\" height=\"" << diagram.getHeight() << "\">\n";
    for (auto& obj : diagram.objects) {
        ss << obj->toSVG() << "\n";
    }
    ss << "</svg>";
    undoStack.push(ss.str());
    isModified = true;
}

void MainWindow::loadFromState(const std::string& state) {
    diagram.objects.clear();
    ui->graphicsView->scene()->clear();
    activeObject = nullptr;
    SVGParser::loadSVGFromString(state, diagram);
    for (auto& obj : diagram.objects) {
        QGraphicsItem* item = obj->getGraphicsItem();
        if (item) {
            item->setFlag(QGraphicsItem::ItemIsMovable, false);
            ui->graphicsView->scene()->addItem(item);
        }
    }
}

void MainWindow::on_btnUndo_clicked() {
    if (undoStack.empty()) return;
    std::stringstream ss;
    ss << "<svg width=\"" << diagram.getWidth() << "\" height=\"" << diagram.getHeight() << "\">\n";
    for (auto& obj : diagram.objects) ss << obj->toSVG() << "\n";
    ss << "</svg>";
    redoStack.push(ss.str());
    std::string prevState = undoStack.top();
    undoStack.pop();
    loadFromState(prevState);
}

void MainWindow::on_btnRedo_clicked() {
    if (redoStack.empty()) return;
    std::stringstream ss;
    ss << "<svg width=\"" << diagram.getWidth() << "\" height=\"" << diagram.getHeight() << "\">\n";
    for (auto& obj : diagram.objects) ss << obj->toSVG() << "\n";
    ss << "</svg>";
    undoStack.push(ss.str());
    std::string nextState = redoStack.top();
    redoStack.pop();
    loadFromState(nextState);
}

void MainWindow::on_btnDelete_clicked() {
    if (!activeObject) return;
    saveUndoState();
    if (activeObject->m_item) {
        ui->graphicsView->scene()->removeItem(activeObject->m_item);
        delete activeObject->m_item;
        activeObject->m_item = nullptr;
    }
    for (auto it = diagram.objects.begin(); it != diagram.objects.end(); ++it) {
        if (*it == activeObject) {
            diagram.objects.erase(it);
            break;
        }
    }
    activeObject = nullptr;
}

void MainWindow::on_btnCut_clicked() {
    if (!activeObject) return;
    on_btnCopy_clicked();
    on_btnDelete_clicked();
}

void MainWindow::on_btnCopy_clicked() {
    if (!activeObject) return;
    clipboardSVG = activeObject->toSVG();
}

void MainWindow::on_btnPaste_clicked() {
    if (clipboardSVG.empty()) return;
    saveUndoState();
    Diagram tempDiagram;
    std::string tempContent = "<svg>" + clipboardSVG + "</svg>";
    SVGParser::loadSVGFromString(tempContent, tempDiagram);
    if (tempDiagram.objects.size() > 0) {
        auto newObj = tempDiagram.objects[0];
        newObj->translate(20, 20);
        diagram.addObject(newObj);
        QGraphicsItem* item = newObj->getGraphicsItem();
        item->setFlag(QGraphicsItem::ItemIsMovable, false);
        ui->graphicsView->scene()->addItem(item);
        activeObject = newObj;
        if (item) item->setSelected(true);
    }
}

void MainWindow::setFillColor(const QColor& color) {
    if (!activeObject) return;
    saveUndoState();
    activeObject->interior_color = color;
    activeObject->updateGraphics(activeObject->m_item);
}

void MainWindow::setStrokeColor(const QColor& color) {
    if (!activeObject) return;
    saveUndoState();
    activeObject->boundary_color = color;
    activeObject->updateGraphics(activeObject->m_item);
}
