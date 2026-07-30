#ifndef POLYLINE_H
#define POLYLINE_H

#include "GraphicsObject.h"
#include <vector>
#include <utility> // For std::pair
#include <string>

class Polyline : public GraphicsObject
{
private:
    std::vector<std::pair<double, double>> points;

public:
    Polyline(double _stroke_width, QColor _boundary_color, QColor _interior_color);

    // Visuals
    void updateGraphics(QGraphicsItem* item) const override;
    QGraphicsItem* getGraphicsItem() const override;

    // Logic
    void syncPosition() override;
    bool contains(double px, double py) const override;
    void translate(double dx, double dy) override;
    void scale(double factor) override;

    // Saving
    std::string toSVG() const override;

    // Setters
    void addPoint(double x, double y);
    bool contains_helper(double x, double y, double x1, double y1, double x2, double y2) const;
};

#endif
