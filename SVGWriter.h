#ifndef SVGWRITER_H
#define SVGWRITER_H

#include <string>
#include "Diagram.h"

class SVGWriter {
public:
    // Static because it's a utility function (no state needed)
    static void saveSVG(const std::string& filename, const Diagram& diagram);
};

#endif
