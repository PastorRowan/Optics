
#include "helpers.h"

#include <FL/platform.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Widget.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Flex.H>
#include <tree_sitter/api.h>

#include <stdexcept>
#include <iostream>

Fl_Color helpers::parseFlColor(const char* hex) {
    uchar r, g, b;
    if (!fl_parse_color(hex, r, g, b))
        return FL_BLACK;
    return fl_rgb_color(r, g, b);
};

const TSLanguage* helpers::getLanguage(const std::string& filePath) {

    size_t extension = filePath.find_last_of('.');

    if (extension == std::string::npos) {
        return nullptr;
    }

    std::string ext = filePath.substr(extension);

    if (ext == ".c") {
        return tree_sitter_c();
    };

    if (
        ext == ".cpp" ||
        ext == ".cc" ||
        ext == ".cxx" ||
        ext == ".hpp" ||
        ext == ".hh" ||
        ext == ".hxx"
    ) {
        return tree_sitter_cpp();
    };

    return nullptr;

};
