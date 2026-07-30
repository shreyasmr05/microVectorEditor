#include "Line.h"
#include "GraphicsObject.h"
#include <sstream>
#include <QGraphicsLineItem>
#include <cmath>
#include <algorithm>
#include <QPen>
#include <QColor>

Line::Line(double _stroke_width, QColor _boundary_color, double _x1, double _y1, double _x2, double _y2)
{
    this->stroke_width = _stroke_width;
    this->boundary_color = _boundary_color;
    // this->interior_color = Qt::transparent;
    this->x1 = _x1; this->y1 = _y1;
    this->x2 = _x2; this->y2 = _y2;
}

QGraphicsItem* Line::getGraphicsItem() const {
    QGraphicsLineItem* item = new QGraphicsLineItem(x1, y1, x2, y2);

    QPen pen(boundary_color);
    pen.setWidthF(stroke_width);
    item->setPen(pen);

    item->setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable);

    m_item = item;
    return item;
}

void Line::updateGraphics(QGraphicsItem* item) const
{
    auto lineItem = dynamic_cast<QGraphicsLineItem*>(item);
    if (lineItem) {
        lineItem->setLine(this->x1, this->y1, this->x2, this->y2);

        QPen pen = lineItem->pen();
        pen.setWidthF(this->stroke_width);
        pen.setColor(this->boundary_color);
        lineItem->setPen(pen);
    }
}

void Line::setEndPoint(double px, double py) {
    x2 = px; y2 = py;
    if (m_item) {
        QGraphicsLineItem* lItem = dynamic_cast<QGraphicsLineItem*>(m_item);
        if(lItem) lItem->setLine(x1, y1, x2, y2);
    }
}

void Line::scale(double factor) {
    x2 = x1 + (x2 - x1) * factor;
    y2 = y1 + (y2 - y1) * factor;

    stroke_width *= factor;
}

void Line::translate(double dx, double dy) {
    x1 += dx; y1 += dy;
    x2 += dx; y2 += dy;
}
bool Line::contains(double x, double y) const {
    double tolerance = std::max(stroke_width, 15.0);
    if (x < std::min(x1, x2) - tolerance || x > std::max(x1, x2) + tolerance) return false;
    if (y < std::min(y1, y2) - tolerance || y > std::max(y1, y2) + tolerance) return false;
    double line_len_sq = (x2-x1)*(x2-x1) + (y2-y1)*(y2-y1);
    if (line_len_sq == 0) return false;
    double cross_product = (y2-y1)*x - (x2-x1)*y + x2*y1 - y2*x1;
    double dist_sq = (cross_product * cross_product) / line_len_sq;

    return dist_sq < (tolerance * tolerance);
}
std::string Line::toSVG() const {
    std::stringstream ss;
    ss << "<line x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 << "\" y2=\"" << y2
       << "\" stroke=\"" << boundary_color.name().toStdString()
       << "\" stroke-width=\"" << stroke_width << "\" />";
    return ss.str();
}
void Line::syncPosition() {
    if (m_item) {
        double dx = m_item->x();
        double dy = m_item->y();
        translate(dx, dy);
        m_item->setPos(0,0);
        QGraphicsLineItem* lItem = dynamic_cast<QGraphicsLineItem*>(m_item);
        if(lItem) lItem->setLine(x1, y1, x2, y2);
    }
}
