
#pragma once

#include <tree_sitter/api.h>

#include <string>
#include <unordered_map>
#include <vector>
#include <FL/Fl_Text_Display.H>

namespace languages {

    struct LanguageConfig {

        static const TSLanguage* DEFAULT_TS_LANGUAGE;
        static const std::string DEFAULT_HIGHLIGHT_QUERY;
        static const std::string DEFAULT_TAGS_QUERY;

        const TSLanguage* tsLanguage = DEFAULT_TS_LANGUAGE;

        std::string highlightQuery = DEFAULT_HIGHLIGHT_QUERY;

        std::string tagsQuery = DEFAULT_TAGS_QUERY;

        std::unordered_map<std::string, char> captureStyles = {};

        std::vector<Fl_Text_Display::Style_Table_Entry> styleTable;

        void loadJson(
            const std::string& json
        );

        LanguageConfig(
            const TSLanguage* treeSitterLanguage,
            std::string highlightQuery,
            std::string tagsQuery,
            std::unordered_map<std::string, char> captureStyles,
            std::unordered_map<char, Fl_Color> styles
        );

    };

};
