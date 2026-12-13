
#include "helpers.h"

#include <FL/Enumerations.H>
#include <FL/platform.H>

TSPoint helpers::advancePoint(
    TSPoint point,
    const char* text,
    std::size_t length
) {
    for (size_t i = 0; i < length; ++i) {
        if (text[i] == '\n') {
            ++point.row;
            point.column = 0;
        } else {
            ++point.column;
        };
    };
    return point;
};

Fl_Color helpers::parseFlColor(const char* hex) {
    uchar r, g, b;
    if (!fl_parse_color(hex, r, g, b))
        return FL_BLACK;
    return fl_rgb_color(r, g, b);
};
