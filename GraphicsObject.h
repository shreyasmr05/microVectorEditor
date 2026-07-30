#ifndef GRAPHICSOBJECT_H
#define GRAPHICSOBJECT_H

#include <string>
#include <vector>
#include <QGraphicsItem>
#include <iostream> // For debugging if needed

class GraphicsObject
{

public:
    // Core attributes shared by all shapes
    mutable QGraphicsItem* m_item = nullptr;
    double stroke_width;
    QColor boundary_color;
    QColor interior_color;

    virtual ~GraphicsObject() {}

    // --- 1. CORE VISUALIZATION ---
    // Creates the Qt Item (called once when adding to scene)
    virtual QGraphicsItem* getGraphicsItem() const = 0;

    // Updates the visual look (called when sliders/colors change)
    virtual void updateGraphics(QGraphicsItem* item) const = 0;

    // --- 2. LOGIC & MATH ---
    // Syncs C++ variables (x, y) with the Qt Item's position (after dragging)
    virtual void syncPosition() = 0;

    // Checks if a point is inside the shape (for your custom model logic)
    virtual bool contains(double x, double y) const = 0;

    // Moves the internal variables
    virtual void translate(double dx, double dy) = 0;

    // Scales internal dimensions
    virtual void scale(double factor) = 0;

    // --- 3. SAVING ---
    virtual std::string toSVG() const = 0;

    // --- 4. HELPERS ---
    // Checks if this C++ object owns the given Qt Item
    bool isLinkedTo(QGraphicsItem* item) const {
        return m_item == item;
    }

    // Returns the current Qt Item (if needed)
    QGraphicsItem* getExistingItem() const {
        return m_item;
    }
};

#endif // GRAPHICSOBJECT_H
