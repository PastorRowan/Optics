
#pragma once

#include "languages/LanguageConfig.h"

#include <tree_sitter/api.h>

namespace languages {

    extern const TSLanguage* DEFAULT_CPP_TS_LANGUAGE;

    extern const std::string DEFAULT_CPP_TAGS_QUERY;

    extern const std::string DEFAULT_CPP_HIGHLIGHT_QUERY;

    extern const std::unordered_map<std::string, char> DEFAULT_CPP_LANGUAGE_CAPTURE_STYLES;

    extern const std::unordered_map<char, Fl_Color> DEFAULT_CPP_STYLES;

    extern const LanguageConfig DEFAULT_CPP_LANGUAGE_CONFIG;

    /*
    extern const char* DEFAULT_CPP_LANGUAGE_CONFIG_JSON;
    */

};
