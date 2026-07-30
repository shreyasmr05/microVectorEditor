#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "GraphicsObject.h"
#include <string>

class Rectangle : public GraphicsObject
{
private:
    double x, y, rect_width, rect_height;
    double rx, ry; // Corner Radius

public:
    Rectangle(double stroke_width, QColor boundary_color, QColor interior_color, double x, double y, double rect_width, double rect_height, double rx = 0, double ry = 0);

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

    // Setters specific to Rectangle
    void setCornerRadius(double radius);
    void setRect(double newX, double newY, double newW, double newH);
};

#endif
