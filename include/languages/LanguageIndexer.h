
#pragma once

#include "languages/LanguageConfig.h"
#include "Tags.h"

#include <tree_sitter/api.h>

#include <FL/Fl_Text_Display.H>

#include <memory>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <utility>

namespace languages {

    class LanguageIndexer {

        public:

            typedef const TSLanguage* TreeSitterLanguage;
            typedef std::unique_ptr<TSParser, decltype(&ts_parser_delete)> Parser;
            typedef std::unique_ptr<TSTree, decltype(&ts_tree_delete)> SyntaxTree;
            typedef std::unique_ptr<TSQuery, decltype(&ts_query_delete)> TsTagsQuery;
            typedef std::unique_ptr<TSQueryCursor, decltype(&ts_query_cursor_delete)> QueryCursor;

            typedef std::string CaptureName;
            typedef std::unordered_map<CaptureName, char> CaptureStyles;

            typedef Fl_Text_Display::Style_Table_Entry Style;

        private:

            TreeSitterLanguage treeSitterLanguage;
            Parser parser;
            SyntaxTree syntaxTree;

            TsTagsQuery tsTagsQuery;
            QueryCursor queryCursor;
            std::string tagsQuery;

        protected:

        public:

            static LanguageIndexer getLanguageIndexer(
                const std::string& filePath
            );

            LanguageIndexer(
                languages::LanguageConfig languageConfig
            );

            LanguageIndexer(const LanguageIndexer&) = delete;
            LanguageIndexer& operator=(const LanguageIndexer&) = delete;

            LanguageIndexer(LanguageIndexer&&) noexcept = default;
            LanguageIndexer& operator=(LanguageIndexer&&) noexcept = default;

            TreeSitterLanguage getLanguage() const;

            Tags getTags(
                const std::string& sourceCode
            );

    };

};
