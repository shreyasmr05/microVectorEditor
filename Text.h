#ifndef TEXT_H
#define TEXT_H

#include "GraphicsObject.h"
#include <string>
#include <QColor> // Added

class Text : public GraphicsObject
{
private:
    double x, y;
    std::string content;
    double font_size;

public:
    // FIX: Changed std::string to QColor to match your .cpp file
    Text(double stroke_width, QColor boundary_color, QColor interior_color,
         double x, double y, std::string content, double font_size);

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
};

#endif
