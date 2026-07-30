#include "SVGParser.h"
#include "SVGUtils.h"
#include "ShapeParsers.h"
#include "SVGParser.h"
#include <fstream>
#include <sstream>
#include <iostream>

void SVGParser::loadSVGFromString(const std::string &content, Diagram &diagram)
{
    diagram.objects.clear();

    size_t i = 0;
    while (true) {
        std::pair<int, int> pos = SVGUtils::findBoundary(content, i);

        if (pos.first == -1) break;

        if (content.compare(pos.first + 1, 4, "rect") == 0) {
            ShapeParsers::parseRect(content, pos, diagram);
        }
        else if (content.compare(pos.first + 1, 6, "circle") == 0) {
            ShapeParsers::parseCircle(content, pos, diagram);
        }
        else if (content.compare(pos.first + 1, 4, "line") == 0) {
            ShapeParsers::parseLine(content, pos, diagram);
        }
        else if (content.compare(pos.first + 1, 8, "polyline") == 0) {
            ShapeParsers::parsePolyline(content, pos, diagram);
        }
        else if (content.compare(pos.first + 1, 7, "polygon") == 0) {
            ShapeParsers::parsePolygon(content, pos, diagram);
        }
        else if (content.compare(pos.first + 1, 4, "text") == 0) {
            ShapeParsers::parseText(content, pos, diagram);
        }
        else if (content.compare(pos.first + 1, 3, "svg") == 0) {
            ShapeParsers::parseSVGHeader(content, pos, diagram);
        }

        i = pos.second + 1;
    }
}

void SVGParser::loadSVG(const std::string &filename, Diagram &diagram)
{
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    std::stringstream buffer;
    buffer << in.rdbuf();

    loadSVGFromString(buffer.str(), diagram);
}
