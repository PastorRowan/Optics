
#pragma once

#include <cstddef>
#include <FL/Enumerations.H>
#include <string>
#include <tree_sitter/api.h>
class Fl_Widget;
class Fl_Flex;
class TSPoint;

extern "C" {
    const TSLanguage* tree_sitter_c();
    const TSLanguage* tree_sitter_cpp();
}

namespace helpers {

    Fl_Color parseFlColor(const char* hex);

    const TSLanguage* getLanguage(const std::string& filePath);

};
