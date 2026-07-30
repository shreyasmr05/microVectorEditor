#include "SVGWriter.h"
#include <fstream>
#include <iostream>

void SVGWriter::saveSVG(const std::string& filename, const Diagram& diagram) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }

    out << "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n";
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" width=\""
        << diagram.getWidth() << "\" height=\"" << diagram.getHeight() << "\">\n";

    for (const auto& obj : diagram.objects) {
        if (obj) {
            out << "  " << obj->toSVG() << "\n";
        }
    }

    out << "</svg>";
    out.close();
}
