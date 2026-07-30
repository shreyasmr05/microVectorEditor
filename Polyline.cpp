#include "Polyline.h"
#include "Line.h"
#include "GraphicsObject.h"
#include <vector>
#include <sstream>
#include <algorithm> // Required for std::max/min
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QString>

Polyline::Polyline(double _stroke_width, QColor _boundary_color, QColor _interior_color)
{
    this->stroke_width = _stroke_width;
    this->boundary_color = _boundary_color;
    this->interior_color = _interior_color; // Polylines usually don't fill, but we store it just in case
}

QGraphicsItem* Polyline::getGraphicsItem() const {
    QPainterPath path;
    if (!points.empty()) {
        path.moveTo(points[0].first, points[0].second);
        for (size_t i = 1; i < points.size(); ++i) {
            path.lineTo(points[i].first, points[i].second);
        }
    }
    QGraphicsPathItem* item = new QGraphicsPathItem(path);
    QPen pen(boundary_color);
    pen.setWidthF(stroke_width);
    item->setPen(pen);
    item->setBrush(Qt::NoBrush);
    item->setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable);
    m_item = item;
    return item;
}

void Polyline::updateGraphics(QGraphicsItem* item) const
{
    auto pathItem = dynamic_cast<QGraphicsPathItem*>(item);
    if (pathItem) {
        QPainterPath path;
        if (!points.empty()) {
            path.moveTo(points[0].first, points[0].second);
            for (size_t i = 1; i < points.size(); ++i) {
                path.lineTo(points[i].first, points[i].second);
            }
        }
        pathItem->setPath(path);
        QPen pen = pathItem->pen();
        pen.setWidthF(this->stroke_width);
        pen.setColor(this->boundary_color);
        pathItem->setPen(pen);
    }
}

void Polyline::addPoint(double x, double y) {
    points.push_back({x, y});
}

void Polyline::scale(double factor) {
    if (points.empty()) return;
    double pivotx = (points.front().first + points.back().first) / 2.0;
    double pivoty = (points.front().second + points.back().second) / 2.0;

    for (auto& p : points) {
        p.first = pivotx + (p.first - pivotx) * factor;
        p.second = pivoty + (p.second - pivoty) * factor;
    }

    stroke_width *= factor;
}

void Polyline::translate(double dx, double dy) {
    for (auto& p : points) {
        p.first += dx;
        p.second += dy;
    }
}

bool Polyline::contains_helper(double x, double y, double x1, double y1, double x2, double y2) const {
    double tolerance = std::max(stroke_width, 5.0); // Minimum 5 pixels hit area

    if (x < std::min(x1, x2) - tolerance || x > std::max(x1, x2) + tolerance) return false;
    if (y < std::min(y1, y2) - tolerance || y > std::max(y1, y2) + tolerance) return false;

    double line_len_sq = (x2-x1)*(x2-x1) + (y2-y1)*(y2-y1);

    if (line_len_sq == 0) return false;

    double cross_product = (y2-y1)*x - (x2-x1)*y + x2*y1 - y2*x1;
    double dist_sq = (cross_product * cross_product) / line_len_sq;

    return dist_sq < (tolerance * tolerance);
}

bool Polyline::contains(double px, double py) const {
    for (size_t i = 1; i < points.size(); ++i) {
        if(contains_helper(px, py, points[i].first, points[i].second, points[i-1].first, points[i-1].second)) return true;
    }
    return false;
}

std::string Polyline::toSVG() const {
    std::stringstream ss;
    ss << "<polyline points=\"";
    for (size_t i = 0; i < points.size(); ++i) {
        if (i > 0) ss << " ";
        ss << points[i].first << "," << points[i].second;
    }
    ss << "\" fill=\"none\" stroke=\"" << boundary_color.name().toStdString()
       << "\" stroke-width=\"" << stroke_width << "\" />";
    return ss.str();
}

void Polyline::syncPosition() {
    if (m_item) {
        double dx = m_item->x();
        double dy = m_item->y();
        translate(dx, dy);
        m_item->setPos(0,0);
        QGraphicsPathItem* pItem = dynamic_cast<QGraphicsPathItem*>(m_item);
        if(pItem) {
            QPainterPath path;
            if (!points.empty()) {
                path.moveTo(points[0].first, points[0].second);
                for (size_t i = 1; i < points.size(); ++i) {
                    path.lineTo(points[i].first, points[i].second);
                }
            }
            pItem->setPath(path);
        }
    }
}
