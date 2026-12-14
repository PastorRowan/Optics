

#include "languages/CLanguage.h"

extern "C" {
    const TSLanguage* tree_sitter_c();
};

const TSLanguage* languages::DEFAULT_C_TS_LANGUAGE = tree_sitter_c();

const std::string languages::DEFAULT_C_TAGS_QUERY = R"tagsQuery(

)tagsQuery";

const std::string languages::DEFAULT_C_HIGHLIGHT_QUERY = R"highlightQuery(

)highlightQuery";

const std::unordered_map<std::string, char> languages::DEFAULT_C_LANGUAGE_CAPTURE_STYLES = {

};

const std::unordered_map<char, Fl_Color> languages::DEFAULT_C_STYLES = {

};

const languages::LanguageConfig languages::DEFAULT_C_LANGUAGE_CONFIG(
    DEFAULT_C_TS_LANGUAGE,
    DEFAULT_C_HIGHLIGHT_QUERY,
    DEFAULT_C_TAGS_QUERY,
    DEFAULT_C_LANGUAGE_CAPTURE_STYLES,
    DEFAULT_C_STYLES
);

/*
const char* DEFAULT_C_LANGUAGE_CONFIG_JSON =  R"json(
{
    "highlightQuery": "

${DEFAULT_C_HIGHLIGHT_QUERY}

    ",

    "captureStyles": "
        ${DEFAULT_C_LANGUAGE_CAPTURE_STYLES}
    "

    "tagsQuery": "

        ${DEFAULT_C_TAGS_QUERY}

    ",

    "styles": ${DEFAULT_C_STYLES}
}

)json";
*/
