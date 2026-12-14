
#pragma once

#include <tree_sitter/api.h>
#include <FL/Fl_Text_Display.H>
#include <string>

namespace helpers {

    TSPoint advancePoint(
        TSPoint point,
        const char* text,
        std::size_t length
    );

    Fl_Color parseFlColor(const char* hex);

    Fl_Text_Display::Style_Table_Entry createStyle(
        Fl_Text_Display::Style_Table_Entry style = {
            .color = fl_rgb_color(212, 212, 212),
            .font = FL_COURIER,
            .size = 14
        }
    );

    std::string readFile(
        const std::string& filePath
    );

};
