
#include "languages/LanguageIndexer.h"
#include "helpers.h"

#include <stdexcept>
#include <iostream>

languages::LanguageIndexer::LanguageIndexer(
    languages::LanguageConfig languageConfig
):
    treeSitterLanguage(languageConfig.tsLanguage),
    parser(nullptr, ts_parser_delete),
    syntaxTree(nullptr, ts_tree_delete),
    tagsQuery(languageConfig.tagsQuery),
    tsTagsQuery(nullptr, ts_query_delete),
    queryCursor(nullptr, ts_query_cursor_delete) {

    // Create parser.
    parser.reset(ts_parser_new());

    if (!parser) {
        throw std::runtime_error("Failed to create Tree-sitter parser");
    };

    // Set language.
    if (!ts_parser_set_language(parser.get(), treeSitterLanguage)) {
        throw std::runtime_error("Failed to set Tree-sitter language");
    };

    // Compile highlighting query.
    uint32_t errorOffset = 0;
    TSQueryError errorType = TSQueryErrorNone;

    tsTagsQuery.reset(
        ts_query_new(
            treeSitterLanguage,
            tagsQuery.c_str(),
            static_cast<uint32_t>(tagsQuery.size()),
            &errorOffset,
            &errorType
        )
    );

    if (!tsTagsQuery) {
        const char* errorTypeName = "Unknown";
        switch (errorType) {
            case TSQueryErrorSyntax:
                errorTypeName = "Syntax";
                break;
            case TSQueryErrorNodeType:
                errorTypeName = "NodeType";
                break;
            case TSQueryErrorField:
                errorTypeName = "Field";
                break;
            case TSQueryErrorCapture:
                errorTypeName = "Capture";
                break;
            case TSQueryErrorStructure:
                errorTypeName = "Structure";
                break;
            default:
                break;
        };
        std::cerr
            << "Failed to compile highlighting query!" <<std::endl
            << "Error type: " << errorTypeName << std::endl
            << "Error offset: " << errorOffset << std::endl
        ;
        const std::size_t start = errorOffset > 40 ? errorOffset - 40 : 0;
        const std::size_t length = std::min(
            tagsQuery.size() - start,
            static_cast<std::size_t>(80)
        );
        std::cerr
            << "Query context: " << tagsQuery.substr(start, length) << std::endl
            << std::endl
        ;
        std::cerr << "\nFull query with error position:\n";

        for (std::size_t i = 0; i < tagsQuery.size(); ++i) {
            if (i == errorOffset) {
                std::cerr << "\n>>> ERROR HERE >>>\n";
            }

            std::cerr << tagsQuery[i];
        }

        std::cerr << '\n';
        throw std::runtime_error(
            "Failed to compile highlighting query"
        );
    };

    // Create reusable query cursor.
    queryCursor.reset(ts_query_cursor_new());

    if (!queryCursor) {
        throw std::runtime_error("Failed to create Tree-sitter query cursor");
    };

};

languages::LanguageIndexer::TreeSitterLanguage languages::LanguageIndexer::getLanguage() const {
    return treeSitterLanguage;
};

std::string languages::LanguageIndexer::getTags(

);
