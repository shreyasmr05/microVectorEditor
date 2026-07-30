#ifndef SHAPEPARSERS_H
#define SHAPEPARSERS_H

#include <string>
#include <utility>
#include "Diagram.h"

// Each function takes the raw tag string (e.g. "<rect x='10'.../>")
// extracts the numbers using SVGUtils, creates the Object, and adds it to Diagram.
class ShapeParsers{
public:
static void parseRect(const std::string& content, std::pair<int, int> range, Diagram& diagram);
static void parseCircle(const std::string& content, std::pair<int, int> range, Diagram& diagram);
static void parseLine(const std::string& content, std::pair<int, int> range, Diagram& diagram);
static void parsePolyline(const std::string& content, std::pair<int, int> range, Diagram& diagram);
static void parsePolygon(const std::string& content, std::pair<int, int> range, Diagram& diagram); // For Hexagon
static void parseText(const std::string& content, std::pair<int, int> range, Diagram& diagram);
static void parseSVGHeader(const std::string& content, std::pair<int, int> range, Diagram& diagram);
};
#endif // SHAPEPARSERS_H
