#include "canvasview.h"

canvasview::canvasview(QWidget *parent) : QGraphicsView(parent)
{
    setRenderHint(QPainter::Antialiasing);
}

void canvasview::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit mousePressed(mapToScene(event->pos()));
    }

    if (!isDrawingMode) {
        QGraphicsView::mousePressEvent(event);
    }
}

void canvasview::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        emit mouseDragged(mapToScene(event->pos()));
    }

    if (!isDrawingMode) {
        QGraphicsView::mouseMoveEvent(event);
    }
}

void canvasview::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit mouseReleased(mapToScene(event->pos()));
    }
    QGraphicsView::mouseReleaseEvent(event);
}
