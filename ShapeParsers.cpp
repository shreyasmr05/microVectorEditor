#include "ShapeParsers.h"
#include "SVGUtils.h"
#include "GraphicsObject.h"
#include "Rectangle.h"
#include "Circle.h"
#include "Line.h"
#include "Hexagon.h"
#include "Text.h"
#include "Polyline.h"
#include <algorithm>
#include <sstream>
#include <cmath>
#include <vector>
#include <QColor> // Required for QColor
#include <QString>

static QColor parseColor(const std::string& colorStr) {
    if (colorStr.empty() || colorStr == "none") {
        return Qt::transparent; // Alpha = 0
    }
    return QColor(QString::fromStdString(colorStr));
}

void ShapeParsers::parseRect(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    double x = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "x"));
    double y = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "y"));
    double w = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "width"));
    double h = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "height"));
    double sw = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "stroke-width"));
    double rx = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "rx"));
    double ry = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "ry"));
    QColor fill = parseColor(SVGUtils::getAttribute(content, range, "fill"));
    QColor stroke = parseColor(SVGUtils::getAttribute(content, range, "stroke"));
    diagram.objects.push_back(std::make_shared<Rectangle>(sw, stroke, fill, x, y, w, h, rx, ry));
}

void ShapeParsers::parseCircle(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    double cx = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "cx"));
    double cy = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "cy"));
    double r = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "r"));
    double sw = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "stroke-width"));
    QColor fill = parseColor(SVGUtils::getAttribute(content, range, "fill"));
    QColor stroke = parseColor(SVGUtils::getAttribute(content, range, "stroke"));
    diagram.objects.push_back(std::make_shared<Circle>(sw, stroke, fill, cx, cy, r));
}

void ShapeParsers::parseLine(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    double x1 = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "x1"));
    double y1 = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "y1"));
    double x2 = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "x2"));
    double y2 = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "y2"));
    double sw = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "stroke-width"));
    QColor stroke = parseColor(SVGUtils::getAttribute(content, range, "stroke"));
    diagram.objects.push_back(std::make_shared<Line>(sw, stroke, x1, y1, x2, y2));
}

void ShapeParsers::parsePolyline(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    std::string points = SVGUtils::getAttribute(content, range, "points");
    double sw = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "stroke-width"));
    if (sw == 0) sw = 1.0;
    std::string strokeStr = SVGUtils::getAttribute(content, range, "stroke");
    QColor stroke = strokeStr.empty() ? Qt::black : parseColor(strokeStr);
    QColor fill = parseColor(SVGUtils::getAttribute(content, range, "fill"));

    auto poly = std::make_shared<Polyline>(sw, stroke, fill);

    std::replace(points.begin(), points.end(), ',', ' ');
    std::stringstream ss(points);
    double px, py;
    while(ss >> px >> py) {
        poly->addPoint(px, py);
    }
    diagram.objects.push_back(poly);
}

void ShapeParsers::parsePolygon(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    std::string pointsStr = SVGUtils::getAttribute(content, range, "points");
    double sw = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "stroke-width"));
    if (sw == 0) sw = 1.0;
    std::string strokeStr = SVGUtils::getAttribute(content, range, "stroke");
    QColor stroke = strokeStr.empty() ? Qt::black : parseColor(strokeStr);
    QColor fill = parseColor(SVGUtils::getAttribute(content, range, "fill"));

    std::vector<std::pair<double, double>> points;
    std::replace(pointsStr.begin(), pointsStr.end(), ',', ' ');
    std::stringstream ss(pointsStr);
    double px, py;
    while(ss >> px >> py) {
        points.push_back({px, py});
    }

    if (!points.empty()) {
        double sumX = 0, sumY = 0;
        for (auto& p : points) {
            sumX += p.first;
            sumY += p.second;
        }
        double cx = sumX / points.size();
        double cy = sumY / points.size();
        double r = std::hypot(points[0].first - cx, points[0].second - cy);
        diagram.objects.push_back(std::make_shared<Hexagon>(sw, stroke, fill, cx, cy, r));
    }
}

void ShapeParsers::parseText(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    double x = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "x"));
    double y = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "y"));
    double fontSize = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "font-size"));

    size_t contentStart = content.find('>', range.first) + 1;
    size_t contentEnd = content.find("</text>", contentStart);

    std::string textContent = "";
    if (contentEnd != std::string::npos && contentEnd > contentStart) {
        textContent = content.substr(contentStart, contentEnd - contentStart);
    }

    diagram.objects.push_back(std::make_shared<Text>(0, Qt::transparent, Qt::black, x, y, textContent, fontSize));
}

void ShapeParsers::parseSVGHeader(const std::string& content, std::pair<int, int> range, Diagram& diagram) {
    double w = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "width"));
    double h = SVGUtils::toDouble(SVGUtils::getAttribute(content, range, "height"));
    if (w > 0) diagram.setWidth(w);
    if (h > 0) diagram.setHeight(h);
}
