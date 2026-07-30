#ifndef CANVASVIEW_H
#define CANVASVIEW_H

#include <QGraphicsView>
#include <QMouseEvent>

class canvasview : public QGraphicsView
{
    Q_OBJECT

public:
    explicit canvasview(QWidget *parent = nullptr);
    bool isDrawingMode = false; // Public flag to toggle behavior

signals:
    // We emit signals so MainWindow (the Controller) can handle the logic
    void mousePressed(QPointF pos);
    void mouseDragged(QPointF pos);
    void mouseReleased(QPointF pos);

protected:
    // Overrides to capture events
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
};

#endif // CANVASVIEW_H
