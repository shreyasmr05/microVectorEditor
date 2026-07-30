#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <stack>
#include <memory>
#include <vector>
#include <QGraphicsScene>
#include <QColor>
#include "Diagram.h"
#include "Rectangle.h"
#include "Circle.h"
#include "Hexagon.h"
#include "Line.h"
#include "Polyline.h"
#include "Text.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

enum Mode { MODE_SELECT, MODE_RECT, MODE_CIRCLE, MODE_HEXAGON, MODE_LINE, MODE_FREEHAND, MODE_TEXT };

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnSelect_clicked();
    void on_btnAddRect_clicked();
    void on_btnAddCircle_clicked();
    void on_btnAddHexagon_clicked();
    void on_btnAddLine_clicked();
    void on_btnFreehand_clicked();
    void on_btnAddText_clicked();
    void on_btnNew_clicked();
    void on_btnOpen_clicked();
    void on_btnSave_clicked();
    void on_btnSaveAs_clicked();
    void on_btnClose_clicked();
    void on_sliderScale_valueChanged(int value);
    void on_sliderReleased();
    void on_sliderStroke_valueChanged(int value);
    void on_sliderStroke_sliderReleased();
    void on_sliderRadius_valueChanged(int value);
    void on_btnUndo_clicked();
    void on_btnRedo_clicked();
    void on_btnCopy_clicked();
    void on_btnCut_clicked();
    void on_btnPaste_clicked();
    void on_btnDelete_clicked();
    void on_btnToggleStroke_clicked();

private:
    Ui::MainWindow *ui;
    Diagram diagram;
    QColor theme = Qt::black;
    int m_lastScaleValue = 100;
    int m_lastStrokeScale = 100;
    std::shared_ptr<GraphicsObject> activeObject = nullptr;
    Mode currentMode = MODE_SELECT;
    std::string currentFilePath = "";
    bool isModified = false;
    std::stack<std::string> undoStack, redoStack;
    std::string clipboardSVG;
    QPointF lastDrawPos;
    std::shared_ptr<Rectangle> currentRect;
    std::shared_ptr<Circle> currentCircle;
    std::shared_ptr<Hexagon> currentHex;
    std::shared_ptr<Line> currentLine;
    std::shared_ptr<Polyline> currentPolyline;

    void saveUndoState();
    void loadFromState(const std::string& state);
    void setFillColor(const QColor& color);
    void setStrokeColor(const QColor& color);
    void handleMousePress(QPointF pos);
    void handleMouseDrag(QPointF pos);
    void handleMouseRelease(QPointF pos);
};
#endif
