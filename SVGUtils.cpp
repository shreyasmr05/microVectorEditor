#include "SVGUtils.h"
#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>

double SVGUtils::toDouble(std::string s) {
    if (s.empty()) return 0.0;
    try {
        return std::stod(s);
    } catch (...) {
        return 0.0;
    }
}

std::string SVGUtils::getAttribute(const std::string &content, std::pair<int, int> range, const std::string &key)
{
    if (range.first == -1 || range.second == -1) return "";

    std::string tag = content.substr(range.first, range.second - range.first + 1);

    std::string searchKey = key + "=\"";
    size_t pos = tag.find(searchKey);

    if (pos == std::string::npos) {
        searchKey = key + "='";
        pos = tag.find(searchKey);
    }
    if (pos == std::string::npos) return "";

    size_t start = pos + searchKey.length();
    size_t end = tag.find_first_of("\"'", start);
    if (end == std::string::npos) return "";

    return tag.substr(start, end - start);
}

std::pair<int, int> SVGUtils::findBoundary(const std::string& content, int i) {
    size_t start = content.find('<', i);
    if (start == std::string::npos) return {-1, -1};

    size_t end = content.find('>', start);
    if (end == std::string::npos) return {-1, -1};

    if (content.compare(start, 5, "<text") == 0) {
        size_t closing = content.find("</text>", start);
        if (closing != std::string::npos) {
            end = closing + 6;
        }
    }
    return {(int)start, (int)end};
}
