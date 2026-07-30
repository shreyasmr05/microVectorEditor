#include "GraphicsObject.h"
#include <cmath>
#include <string>
#include <vector>
#include <QGraphicsPolygonItem>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QString>
#include <QPolygonF>
#include <sstream>
#include <QPointF>
#include "Hexagon.h"
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
Hexagon::Hexagon(double _stroke_width, QColor _boundary_color, QColor _interior_color, double _cx, double _cy, double _r)
{
    this->stroke_width = _stroke_width;
    this->boundary_color = _boundary_color;
    this->interior_color = _interior_color;
    this->cx = _cx; this->cy = _cy; this->r = _r;
}
QGraphicsItem* Hexagon::getGraphicsItem() const {
    QPolygonF polygonPoints;
    for (int i = 0; i < 6; i++) {
        double angle = i * M_PI / 3.0;
        double x = cx + r * cos(angle);
        double y = cy + r * sin(angle);
        polygonPoints << QPointF(x, y);
    }
    QGraphicsPolygonItem* item = new QGraphicsPolygonItem(polygonPoints);
    QBrush b;
    if (this->interior_color.alpha() == 0) {
        b.setStyle(Qt::NoBrush);
    }else{
        b.setColor(interior_color);
        b.setStyle(Qt::SolidPattern);
    }
    item->setBrush(b);
    QPen pen;
    pen.setColor(boundary_color);
    pen.setWidthF(stroke_width);
    item->setPen(pen);
    item->setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable);
    m_item = item;
    return item;
}
void Hexagon::updateGraphics(QGraphicsItem* item) const
{
    auto polyItem = dynamic_cast<QGraphicsPolygonItem*>(item);
    if (polyItem) {
        QPolygonF polygonPoints;
        for (int i = 0; i < 6; i++) {
            double angle = i * M_PI / 3.0;
            double x = cx + r * cos(angle);
            double y = cy + r * sin(angle);
            polygonPoints << QPointF(x, y);
        }
        polyItem->setPolygon(polygonPoints);
        QPen pen = polyItem->pen();
        pen.setWidthF(this->stroke_width);
        pen.setColor(this->boundary_color);
        polyItem->setPen(pen);
        QBrush b;
        if (this->interior_color.alpha() == 0) {
            b.setStyle(Qt::NoBrush);
        } else {
            b.setColor(this->interior_color);
            b.setStyle(Qt::SolidPattern);
        }
        polyItem->setBrush(b);
    }
}
bool Hexagon::contains(double px, double py) const {
    return (((this->cx - px) * (this->cx - px) + (this->cy - py) * (this->cy - py)) <= this->r * this->r);
}
void Hexagon::translate(double dx, double dy) { this->cx += dx; this->cy += dy; }
void Hexagon::scale(double factor) { this->r *= factor; this->stroke_width *= factor; }
std::string Hexagon::toSVG() const {
    std::string points = "";
    for (int i = 0; i < 6; i++) {
        double angle = i * M_PI / 3.0;
        double x = cx + r * cos(angle);
        double y = cy + r * sin(angle);
        points += std::to_string(x) + "," + std::to_string(y);
        if (i < 5) points += " ";
    }
    std::stringstream ss;
    ss<< "<polygon "<<
        "fill=\"" << (interior_color.alpha() == 0 ? "none" : interior_color.name().toStdString()) << "\" "<<
        "stroke=\"" << (boundary_color.alpha() == 0 ? "none" : boundary_color.name().toStdString()) << "\" "<<
        "stroke-width=\"" << std::to_string(stroke_width) << "\" "<<
        "points=\"" << points << "\""<<
        " />";
    return ss.str();
}
void Hexagon::syncPosition() {
    if (m_item) {
        double dx = m_item->x();
        double dy = m_item->y();
        this->cx += dx; this->cy += dy;
        m_item->setPos(0,0);
        QPolygonF polygonPoints;
        for (int i = 0; i < 6; i++) {
            double angle = i * M_PI / 3.0;
            double x = cx + r * cos(angle);
            double y = cy + r * sin(angle);
            polygonPoints << QPointF(x, y);
        }
        QGraphicsPolygonItem* hItem = dynamic_cast<QGraphicsPolygonItem*>(m_item);
        if(hItem) hItem->setPolygon(polygonPoints);
    }
}
void Hexagon::setRadius(double newR) {
    this->r = newR;
    if (m_item) {
        updateGraphics(m_item);
    }
}
