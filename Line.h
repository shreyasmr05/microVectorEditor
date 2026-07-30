#ifndef LINE_H
#define LINE_H

#include "GraphicsObject.h"
#include <string>

class Line : public GraphicsObject
{
private:
    double x1, y1, x2, y2;

public:
    Line(double stroke_width, QColor boundary_color,
         double x1, double y1, double x2, double y2);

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
    void setEndPoint(double px, double py);
};

#endif
