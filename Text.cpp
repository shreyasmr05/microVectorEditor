#include "Text.h"
#include "GraphicsObject.h"
#include <string>
#include <QGraphicsTextItem>
#include <QFont>
#include <QColor>
#include <QBrush>
#include <QPen>

Text::Text(double _stroke_width, QColor _boundary_color, QColor _interior_color, double _x, double _y, std::string _content, double _font_size)
{
    this->stroke_width = _stroke_width;
    this->boundary_color = _boundary_color;
    this->interior_color = _interior_color;
    this->x = _x;
    this->y = _y;
    this->content = _content;
    this->font_size = _font_size;
}

QGraphicsItem* Text::getGraphicsItem() const {
    QGraphicsTextItem* item = new QGraphicsTextItem(QString::fromStdString(content));

    // Set Position
    item->setPos(x, y);

    // Set Font
    QFont font;
    font.setPixelSize(static_cast<int>(font_size));
    item->setFont(font);
    item->setDefaultTextColor(interior_color);

    item->setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable);

    m_item = item;

    return item;
}

void Text::updateGraphics(QGraphicsItem* item) const {
    auto textItem = dynamic_cast<QGraphicsTextItem*>(item);
    if (textItem) {
        textItem->setPlainText(QString::fromStdString(content));
        textItem->setPos(x, y);

        QFont f = textItem->font();
        f.setPixelSize(static_cast<int>(font_size));
        textItem->setFont(f);

        textItem->setDefaultTextColor(interior_color);
    }
}

std::string Text::toSVG() const {
    std::string fillStr = (interior_color.alpha() == 0) ? "black" : interior_color.name().toStdString();

    return "<text x=\"" + std::to_string(x) + "\" "
                                              "y=\"" + std::to_string(y) + "\" "
                                 "fill=\"" + fillStr + "\" "
                       "font-size=\"" + std::to_string(font_size) + "\">" +
           content + "</text>";
}

bool Text::contains(double px, double py) const {
    double estimatedWidth = content.length() * (font_size * 0.6);
    return (px >= x && px <= x + estimatedWidth && py >= y && py <= y + font_size);
}

void Text::syncPosition() {
    if (m_item) {
        this->x = m_item->x();
        this->y = m_item->y();
    }
}

void Text::scale(double factor) {
    font_size *= factor;
}

void Text::translate(double dx, double dy) {
    x += dx;
    y += dy;
}
