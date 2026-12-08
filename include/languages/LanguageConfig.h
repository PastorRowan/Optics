#pragma once

#include <tree_sitter/api.h>

#include <FL/Fl.H>
#include <FL/Fl_Text_Display.H>

#include <memory>
#include <string>
#include <unordered_map>

class LanguageConfig {

    protected:

        typedef const TSLanguage* Language;
        typedef std::unique_ptr<TSParser, decltype(&ts_parser_delete)> Parser;
        typedef std::unique_ptr<TSTree, decltype(&ts_tree_delete)> SyntaxTree;
        typedef std::unique_ptr<TSQuery, decltype(&ts_query_delete)> HighlightQuery;

        typedef std::string CaptureName;
        typedef std::unordered_map<CaptureName, char> CaptureStyles;

        typedef Fl_Text_Display::Style_Table_Entry Style;
        typedef const Style* StyleTable;

        static const Fl_Color DEFAULT_TEXT_COLOR;
        static const Fl_Font DEFAULT_FONT;
        static const Fl_Fontsize DEFAULT_FONT_SIZE;
        static const char DEFAULT_NODE_STYLE = 'A';

        Language language;
        Parser parser;
        SyntaxTree syntaxTree;
        HighlightQuery highlightQuery;
        CaptureStyles captureStyles;

        StyleTable styleTable;
        std::size_t numberOfStyles;

    public:

        LanguageConfig(
            Language language,
            const char* query,
            CaptureStyles captureStyles,
            StyleTable styleTable,
            std::size_t numberOfStyles
        );

        LanguageConfig(const LanguageConfig&) = delete;
        LanguageConfig& operator=(const LanguageConfig&) = delete;

        static Style createStyle(
            Style style = {
                .color = DEFAULT_TEXT_COLOR,
                .font = DEFAULT_FONT,
                .size = DEFAULT_FONT_SIZE
            }
        );

        Language getLanguage() const;

        TSParser* getParser() const;

        TSTree* getSyntaxTree() const;

        TSQuery* getHighlightQuery() const;

        CaptureStyles getCaptureStyles() const;

        std::size_t getNumberOfStyles() const;

        char getCaptureStyle(
            const std::string& captureName
        ) const;

        bool parse(
            const std::string& source
        );

};