
#include "languages/LanguageConfig.h"

LanguageConfig::LanguageConfig(
    Language language,
    const char* query,
    CaptureStyles captureStyles,
    StyleTable styleTable,
    std::size_t numberOfStyles
):
    language(language),
    parser(nullptr, ts_parser_delete),
    syntaxTree(nullptr, ts_tree_delete),
    highlightQuery(nullptr, ts_query_delete),
    captureStyles(std::move(captureStyles)),
    styleTable(styleTable),
    numberOfStyles(numberOfStyles) {

    parser.reset(ts_parser_new());

    if (!parser) {
        throw std::runtime_error("Failed to create Tree-sitter parser");
    };

    if (!ts_parser_set_language(parser.get(), language)) {
        throw std::runtime_error("Failed to set Tree-sitter language");
    };

    uint32_t errorOffset = 0;
    TSQueryError errorType = TSQueryErrorNone;

    highlightQuery.reset(
        ts_query_new(
            language,
            query,
            static_cast<uint32_t>(strlen(query)),
            &errorOffset,
            &errorType
        )
    );

    if (!highlightQuery) {
        throw std::runtime_error("Failed to compile highlighting query");
    };

};
