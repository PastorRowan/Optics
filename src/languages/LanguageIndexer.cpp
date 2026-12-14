
#include "languages/LanguageIndexer.h"
#include "languages/getLanguageConfig.h"
#include "helpers.h"

#include <stdexcept>
#include <iostream>

languages::LanguageIndexer languages::LanguageIndexer::getLanguageIndexer(
    const std::string& filePath
) {
    return languages::LanguageIndexer(
        languages::getLanguageConfig(filePath)
    );
};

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
            << "Failed to compile tags query!" <<std::endl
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
            "Failed to compile tags query"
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


Tags languages::LanguageIndexer::getTags(
    const std::string& sourceCode
) {

    // Parse source code.
    syntaxTree.reset(
        ts_parser_parse_string(
            parser.get(),
            nullptr,
            sourceCode.c_str(),
            static_cast<uint32_t>(sourceCode.size())
        )
    );

    if (!syntaxTree) {
        throw std::runtime_error("Failed to parse source code");
    }

    // Execute tags query.
    TSNode rootNode = ts_tree_root_node(syntaxTree.get());

    ts_query_cursor_exec(
        queryCursor.get(),
        tsTagsQuery.get(),
        rootNode
    );

    Tags tags;

    // Read query matches.
    TSQueryMatch match;

    while (ts_query_cursor_next_match(queryCursor.get(), &match)) {

        std::string name;
        std::string kind;
        std::string scope;

        TSNode nameNode = {0};

        for (uint32_t i = 0; i < match.capture_count; ++i) {

            const TSQueryCapture& capture = match.captures[i];

            uint32_t captureNameLength = 0;

            const char* captureName = ts_query_capture_name_for_id(
                tsTagsQuery.get(),
                capture.index,
                &captureNameLength
            );

            const std::string captureNameString(
                captureName,
                captureNameLength
            );

            TSNode node = capture.node;

            // Extract tag name.
            if (captureNameString == "name") {
                nameNode = node;

                const uint32_t start = ts_node_start_byte(node);
                const uint32_t end = ts_node_end_byte(node);

                name = sourceCode.substr(
                    start,
                    end - start
                );
            }

            // Extract tag kind.
            else if (captureNameString.find("definition.") == 0) {
                kind = captureNameString.substr(
                    std::string("definition.").size()
                );
            }

            // Extract scope.
            else if (captureNameString == "scope") {
                const uint32_t start = ts_node_start_byte(node);
                const uint32_t end = ts_node_end_byte(node);

                scope = sourceCode.substr(
                    start,
                    end - start
                );
            }
        }

        if (name.empty() || kind.empty()) {
            continue;
        }

        const TSPoint position = ts_node_start_point(nameNode);

        tags.push_back({
            std::move(name),
            std::move(kind),
            std::move(scope),
            "",
            position.row + 1,
            position.column + 1
        });
    }

    // Reset cursor for the next query execution.
    ts_query_cursor_remove_match(queryCursor.get(), 0);

    return tags;

};
