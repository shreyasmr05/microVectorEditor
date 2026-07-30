#ifndef SVGUTILS_H
#define SVGUTILS_H

#include <string>
#include <utility> // for std::pair

class SVGUtils {
public:
    // Static methods allow you to call SVGUtils::toDouble() without creating an object
    static double toDouble(std::string s);

    static std::pair<int, int> findBoundary(const std::string& content, int i);

    static std::string getAttribute(const std::string &content, std::pair<int, int> range, const std::string &key);
};

#endif // SVGUTILS_H
