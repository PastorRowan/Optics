
#include "languages/LanguageConfig.h"

#include <tree_sitter/api.h>

namespace languages {

    static const TSLanguage* languages::DEFAULT_CPP_TS_LANGUAGE;

    static const std::string DEFAULT_CPP_TAGS_QUERY;

    static const std::string DEFAULT_CPP_HIGHLIGHT_QUERY;

    static const std::unordered_map<std::string, char> DEFAULT_CPP_LANGUAGE_CAPTURE_STYLES;

    static const std::unordered_map<char, Fl_Color> DEFAULT_CPP_STYLES;

    static const languages::LanguageConfig DEFAULT_CPP_LANGUAGE_CONFIG;

    /*
    extern const char* DEFAULT_CPP_LANGUAGE_CONFIG_JSON;
    */

};
