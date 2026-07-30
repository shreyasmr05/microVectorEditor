#include "Circle.h"
#include "GraphicsObject.h"
#include <sstream>
#include <QGraphicsEllipseItem>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QString>

Circle::Circle(double _stroke_width, QColor _boundary_color, QColor _interior_color, double _cx, double _cy, double _r)
{
    this->stroke_width = _stroke_width;
    this->boundary_color = _boundary_color;
    this->interior_color = _interior_color;
    this->cx = _cx; this->cy = _cy; this->r = _r;
}

QGraphicsItem* Circle::getGraphicsItem() const
{
    QGraphicsEllipseItem* item = new QGraphicsEllipseItem(-r, -r, 2*r, 2*r);
    item->setPos(cx, cy);
    QBrush b;
    if(interior_color.alpha() == 0){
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

void Circle::updateGraphics(QGraphicsItem* item) const {
    auto ellipseItem = dynamic_cast<QGraphicsEllipseItem*>(item);
    if(ellipseItem){
        ellipseItem->setRect(-this->r, -this->r, this->r * 2, this->r * 2);
        ellipseItem->setPos(cx,cy);
        QPen pen = ellipseItem->pen();
        pen.setWidthF(this->stroke_width);
        pen.setColor(this->boundary_color);
        ellipseItem->setPen(pen);
        QBrush brush = ellipseItem->brush();
        if (this->interior_color.alpha() == 0) {
            brush.setStyle(Qt::NoBrush);
        } else {
            brush.setColor(this->interior_color);
            brush.setStyle(Qt::SolidPattern);
        }
        ellipseItem->setBrush(brush);
    }
}

void Circle::setRadius(double newR){
    this->r = newR;
    if (m_item) {
        auto eItem = dynamic_cast<QGraphicsEllipseItem*>(m_item);
        if(eItem) eItem->setRect(-r, -r, r*2, r*2);
    }
}

bool Circle::contains(double px, double py) const {
    return ((cx - px) * (cx - px) + (cy - py) * (cy - py)) <= (r * r);
}

void Circle::translate(double dx, double dy) { cx += dx; cy += dy; }

void Circle::scale(double factor) { r *= factor; stroke_width *= factor; }

std::string Circle::toSVG() const {
    std::stringstream ss;
    ss << "<circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"" << r
       << "\" fill=\"" << (interior_color.alpha() == 0 ? "none" : interior_color.name().toStdString())
       << "\" stroke=\"" << (boundary_color.alpha() == 0 ? "none" : boundary_color.name().toStdString())
       << "\" stroke-width=\"" << stroke_width << "\" />";
    return ss.str();
}

void Circle::syncPosition() {
    if (m_item) {
        this->cx = m_item->x();
        this->cy = m_item->y();
    }
}
