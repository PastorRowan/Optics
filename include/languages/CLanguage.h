
#pragma once

#include "languages/LanguageConfig.h"

#include <tree_sitter/api.h>

namespace languages {

    extern const TSLanguage* DEFAULT_C_TS_LANGUAGE;

    extern const std::string DEFAULT_C_TAGS_QUERY;

    extern const std::string DEFAULT_C_HIGHLIGHT_QUERY;

    extern const std::unordered_map<std::string, char> DEFAULT_C_LANGUAGE_CAPTURE_STYLES;

    extern const std::unordered_map<char, Fl_Color> DEFAULT_C_STYLES;

    extern const LanguageConfig DEFAULT_C_LANGUAGE_CONFIG;

    /*
    extern const char* DEFAULT_C_LANGUAGE_CONFIG_JSON;
    */

};
