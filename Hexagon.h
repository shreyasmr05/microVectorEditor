#ifndef HEXAGON_H
#define HEXAGON_H

#include "GraphicsObject.h"
#include <string>

class Hexagon : public GraphicsObject
{
private:
    double cx, cy, r;

public:
    Hexagon(double stroke_width, QColor boundary_color, QColor interior_color,
            double cx, double cy, double r);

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
    void setRadius(double newR);
};

#endif
