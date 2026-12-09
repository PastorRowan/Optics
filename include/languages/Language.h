#pragma once

#include <tree_sitter/api.h>

#include <FL/Fl.H>
#include <FL/Fl_Text_Display.H>

#include <memory>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

class Language {

    private:

        typedef const TSLanguage* TreeSitterLanguage;
        typedef std::unique_ptr<TSParser, decltype(&ts_parser_delete)> Parser;
        typedef std::unique_ptr<TSTree, decltype(&ts_tree_delete)> SyntaxTree;
        typedef std::unique_ptr<TSQuery, decltype(&ts_query_delete)> HighlightQuery;
        typedef std::unique_ptr<TSQueryCursor, decltype(&ts_query_cursor_delete)> QueryCursor;

        typedef std::string CaptureName;
        typedef std::unordered_map<CaptureName, char> CaptureStyles;

        typedef Fl_Text_Display::Style_Table_Entry Style;
        typedef const Style* StyleTable;
        typedef std::size_t NumberOfStyles;

        TreeSitterLanguage treeSitterLanguage;
        Parser parser;
        SyntaxTree syntaxTree;
        HighlightQuery highlightQuery;
        QueryCursor queryCursor;
        CaptureStyles captureStyles;
        std::vector<char> queryCaptureStyles;

        StyleTable styleTable;
        NumberOfStyles numberOfStyles;

    protected:

    public:

        static const Fl_Color DEFAULT_TEXT_COLOR;
        static const Fl_Font DEFAULT_FONT;
        static const Fl_Fontsize DEFAULT_FONT_SIZE;
        static const char DEFAULT_NODE_STYLE = 'A';

        Language(
            TreeSitterLanguage treeSitterLanguageP,
            const char* query,
            CaptureStyles captureStylesP,
            StyleTable styleTableP,
            NumberOfStyles numberOfStylesP
        );

        Language(const Language&) = delete;
        Language& operator=(const Language&) = delete;

        Language(Language&&) noexcept = default;
        Language& operator=(Language&&) noexcept = default;

        static Style createStyle(
            Style style = {
                .color = DEFAULT_TEXT_COLOR,
                .font = DEFAULT_FONT,
                .size = DEFAULT_FONT_SIZE
            }
        );

        TreeSitterLanguage getLanguage() const;

        const CaptureStyles& getCaptureStyles() const;

        const Style* getStyleTable() const;

        NumberOfStyles getNumberOfStyles() const;

        char getCaptureStyle(
            const CaptureName& captureName
        ) const;

        std::string getHighlightStyles(
            int pos,
            int nInserted,
            int nDeleted,
            int nRestyled,
            const char* deletedText,
            const char* sourceCode,
            const uint32_t sourceCodeLength
        );

};
