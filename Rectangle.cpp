#include "Rectangle.h"
#include <sstream>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QString>

Rectangle::Rectangle(double _stroke_width, QColor _boundary_color, QColor _interior_color, double _x, double _y, double _rect_width, double _rect_height, double _rx, double _ry)
{
    this->stroke_width = _stroke_width;
    this->boundary_color = _boundary_color;
    this->interior_color = _interior_color;
    this->x = _x; this->y = _y;
    this->rect_width = _rect_width; this->rect_height = _rect_height;
    this->rx = _rx; this->ry = _ry;
}

QGraphicsItem* Rectangle::getGraphicsItem() const
{
    QPainterPath path;
    path.addRoundedRect(0, 0, this->rect_width, this->rect_height, this->rx, this->ry);

    QGraphicsPathItem* item = new QGraphicsPathItem(path);

    item->setPos(x, y);

    QBrush b;
    if (interior_color == Qt::transparent || interior_color.alpha() == 0) {
        b.setStyle(Qt::NoBrush);
    } else {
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

void Rectangle::updateGraphics(QGraphicsItem *item) const
{
    auto pathItem = dynamic_cast<QGraphicsPathItem*>(item);
    if (pathItem) {
        // Update Position
        pathItem->setPos(this->x, this->y);

        QPainterPath path;
        path.addRoundedRect(0, 0, this->rect_width, this->rect_height, this->rx, this->ry);
        pathItem->setPath(path);

        // Update Pen
        QPen pen = pathItem->pen();
        pen.setWidthF(this->stroke_width);
        pen.setColor(this->boundary_color);
        pathItem->setPen(pen);

        // Update Brush
        QBrush b;
        if (this->interior_color == Qt::transparent || this->interior_color.alpha() == 0) {
            b.setStyle(Qt::NoBrush);
        } else {
            b.setColor(this->interior_color);
            b.setStyle(Qt::SolidPattern);
        }
        pathItem->setBrush(b);
    }
}

void Rectangle::setCornerRadius(double radius)
{
    this->rx = radius;
    this->ry = radius;

    if (m_item) {
        updateGraphics(m_item);
    }
}

void Rectangle::setRect(double newX, double newY, double newW, double newH) {
    this->x = newX; this->y = newY;
    this->rect_width = newW; this->rect_height = newH;

    if (m_item) {
        updateGraphics(m_item);
    }
}

bool Rectangle::contains(double px, double py) const {
    return (px >= x && px <= (x + rect_width)) && (py >= y && py <= (y + rect_height));
}

void Rectangle::translate(double dx, double dy) { x += dx; y += dy; }

std::string Rectangle::toSVG() const {
    std::stringstream ss;
    std::string fillStr = (interior_color.alpha() == 0) ? "none" : interior_color.name().toStdString();
    std::string strokeStr = (boundary_color.alpha() == 0) ? "none" : boundary_color.name().toStdString();

    ss << "<rect x=\"" << x << "\" y=\"" << y << "\" width=\"" << rect_width
       << "\" height=\"" << rect_height
       << "\" fill=\"" << fillStr
       << "\" stroke=\"" << strokeStr
       << "\" stroke-width=\"" << stroke_width
       << "\" rx=\"" << rx << "\" ry=\"" << ry << "\" />";
    return ss.str();
}

void Rectangle::syncPosition() {
    if (m_item) {
        this->x = m_item->x();
        this->y = m_item->y();
    }
}

void Rectangle::scale(double factor) {
    rect_width*=factor;
    rect_height*=factor;
}
