#ifndef SVGPARSER_H
#define SVGPARSER_H

#include <string>
#include "Diagram.h"

class SVGParser
{
public:
    // 1. Load from a physical file (calls the string version internally)
    static void loadSVG(const std::string& filename, Diagram& diagram);

    // 2. Load from a raw string (Used for Undo/Redo/Paste)
    static void loadSVGFromString(const std::string& content, Diagram& diagram);
};

#endif // SVGPARSER_H
