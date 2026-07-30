#ifndef DIAGRAM_H
#define DIAGRAM_H

#include <vector>
#include <memory>
#include "GraphicsObject.h"

class Diagram {
private:
    double width;
    double height;

public:
    // Vector to store all shapes
    std::vector<std::shared_ptr<GraphicsObject>> objects;

    Diagram() : width(800), height(600) {} // Default size

    // --- FIX: ADD GETTERS ---
    double getWidth() const { return width; }
    double getHeight() const { return height; }

    // --- FIX: ADD SETTERS (Used by SVGParser) ---
    void setWidth(double w) { width = w; }
    void setHeight(double h) { height = h; }

    void addObject(std::shared_ptr<GraphicsObject> obj) {
        objects.push_back(obj);
    }
};

#endif // DIAGRAM_H
