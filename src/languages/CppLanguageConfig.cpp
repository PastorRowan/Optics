
#include "languages/CppLanguageConfig.h"
#include "helpers.h"

// #569CD6
// #569CD6

#include <tree_sitter/api.h>

extern "C" const TSLanguage* tree_sitter_cpp();

enum StyleType : char {
    DEFAULT     = 'A',
    DARK_BLUE   = 'B',
    TURQOISE    = 'C',
    GREEN       = 'D',
    GREY        = 'E'
};



const Fl_Text_Display::Style_Table_Entry CPP_STYLE_TABLE[] = {

    // A – DEFAULT          #D4D4D4
    LanguageConfig::createStyle({ .color = fl_rgb_color(212, 212, 212) }),

    // B – DARK BLUE
    LanguageConfig::createStyle({ .color = helpers::parseFlColor("#569cd6") }),

    // C - TURQOISE
    LanguageConfig::createStyle({ .color = helpers::parseFlColor("#79C0FF") }),

    // D - GREEN
    LanguageConfig::createStyle({ .color = helpers::parseFlColor("#4EC9B0") }),

    // E - GREY
    LanguageConfig::createStyle({ .color = helpers::parseFlColor("#D2A8FF") }),

};

const LanguageConfig CPP_LANGUAGE_CONFIG(
    tree_sitter_cpp(),
    {
        // Keywords
        { "keyword.control", DARK_BLUE },
        { "keyword",         DARK_BLUE },

        // Constants
        { "constant.builtin", DARK_BLUE },

        // Types
        { "type.builtin", DARK_BLUE },
        { "type",         GREEN },

        // Namespaces
        { "namespace", GREEN },

        // Functions
        { "function", GREY },

        // Parameters
        { "parameter", TURQOISE },

        // Literals
        { "string",    GREY },
        { "character", GREY },
        { "number",    TURQOISE },

        // Comments
        { "comment", GREEN },

        // Preprocessor
        { "preprocessor", DARK_BLUE },

        // Macros
        { "macro", GREY },

        // Properties
        { "property", TURQOISE },

        // Other
        { "variable.builtin", TURQOISE },
        { "operator", DEFAULT }
    },

    CPP_STYLE_TABLE,
    sizeof(CPP_STYLE_TABLE) / sizeof(CPP_STYLE_TABLE[0])
);
