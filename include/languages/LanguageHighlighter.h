#pragma once

#include "languages/LanguageConfig.h"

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

namespace languages {

    class LanguageHighlighter {

        public:

            typedef const TSLanguage* TreeSitterLanguage;
            typedef std::unique_ptr<TSParser, decltype(&ts_parser_delete)> Parser;
            typedef std::unique_ptr<TSTree, decltype(&ts_tree_delete)> SyntaxTree;
            typedef std::unique_ptr<TSQuery, decltype(&ts_query_delete)> TsHighlightQuery;
            typedef std::unique_ptr<TSQueryCursor, decltype(&ts_query_cursor_delete)> QueryCursor;

            typedef std::string CaptureName;
            typedef std::unordered_map<CaptureName, char> CaptureStyles;

            typedef Fl_Text_Display::Style_Table_Entry Style;

        private:

            TreeSitterLanguage treeSitterLanguage;
            Parser parser;
            SyntaxTree syntaxTree;

            std::string highlightQuery;
            TsHighlightQuery tsHighlightQuery;
            QueryCursor queryCursor;

            CaptureStyles captureStyles;
            std::vector<char> queryCaptureStyles;

            std::vector<Style> styleTable;

        protected:

        public:

            LanguageHighlighter(const LanguageHighlighter&) = delete;
            LanguageHighlighter& operator=(const LanguageHighlighter&) = delete;

            LanguageHighlighter(LanguageHighlighter&&) noexcept = default;
            LanguageHighlighter& operator=(LanguageHighlighter&&) noexcept = default;

            LanguageHighlighter(
                languages::LanguageConfig languageConfig
            );

            static const char DEFAULT_NODE_STYLE;

            static LanguageHighlighter getLanguageHighlighter(
                const std::string& filePath
            );

            TreeSitterLanguage getLanguage() const;

            const CaptureStyles& getCaptureStyles() const;

            const Style* getStyleTable() const;

            std::size_t getNumberOfStyles() const;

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

};
