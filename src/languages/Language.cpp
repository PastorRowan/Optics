
#include "languages/Language.h"
#include "helpers.h"
#include "DJson.h"

#include <stdexcept>
#include <iostream>

const Fl_Color Language::DEFAULT_TEXT_COLOR = fl_rgb_color(212, 212, 212);
const Fl_Font Language::DEFAULT_FONT = FL_COURIER;
const Fl_Fontsize Language::DEFAULT_FONT_SIZE = 14;
const char Language::DEFAULT_NODE_STYLE = 'A';

Language::Language(
    TreeSitterLanguage treeSitterLanguageP,
    const char* languageConfigJson
):
    treeSitterLanguage(treeSitterLanguageP),
    parser(nullptr, ts_parser_delete),
    syntaxTree(nullptr, ts_tree_delete),
    highlightQuery(nullptr, ts_query_delete),
    queryCursor(nullptr, ts_query_cursor_delete) {

    const auto& jsonValue = DJson::initParse(languageConfigJson);

    std::string queryValue;

    if (jsonValue.isObject()) {
        const auto& kvs = jsonValue.getObject().getKeyValues();
        // ─── Query ──────────────────────────────────────
        const auto queryKvCit = kvs.find("highlightQuery");
        if (queryKvCit != kvs.cend()) {
            const auto& value = queryKvCit->second;
            if (value.isString()) {
                queryValue = value.getString();
            };
        };
        // ─── Styles ─────────────────────────────────────
        const auto stylesKvCit = kvs.find("styles");
        if (stylesKvCit != kvs.cend()) {
            const auto& stylesValue = stylesKvCit->second;
            if (stylesValue.isObject()) {
                const auto& stylesKvs = stylesValue.getObject().getKeyValues();
                // Determine the required style table size.
                std::size_t styleCount = 0;
                for (const auto& styleKv : stylesKvs) {
                    const auto& key = styleKv.first;
                    if (key.size() != 1) {
                        continue;
                    };
                    const char styleId = key[0];
                    if (styleId < 'A' || styleId > 'Z') {
                        continue;
                    };
                    styleCount = std::max(
                        styleCount,
                        static_cast<std::size_t>(styleId - 'A' + 1)
                    );
                };
                // Initialise all styles with default formatting.
                styleTable.resize(
                    styleCount,
                    createStyle()
                );
                // Populate the style table.
                for (const auto& styleKv : stylesKvs) {
                    const auto& key = styleKv.first;
                    const auto& value = styleKv.second;
                    if (
                        key.size() != 1 ||
                        !value.isObject()
                    ) {
                        continue;
                    };
                    const char styleId = key[0];
                    if (styleId < 'A' || styleId > 'Z') {
                        continue;
                    };
                    const std::size_t index = static_cast<std::size_t>(styleId - 'A');
                    const auto& properties = value.getObject().getKeyValues();
                    Style style = createStyle();
                    // Read text colour.
                    const auto colorCit = properties.find("color");
                    if (colorCit != properties.cend()) {
                        const auto& colorValue = colorCit->second;
                        if (colorValue.isString()) {
                            style.color = helpers::parseFlColor(
                                colorValue.getString().c_str()
                            );
                        };
                    };
                    styleTable[index] = style;
                };
            };
        };
        // ─── Capture styles ─────────────────────────────
        const auto captureStylesCit = kvs.find("captureStyles");
        if (captureStylesCit != kvs.cend()) {
            const auto& value = captureStylesCit->second;
            if (value.isObject()) {
                const auto& captureKvs = value.getObject().getKeyValues();
                for (const auto& captureKv : captureKvs) {
                    const auto& key = captureKv.first;
                    const auto& captureValue = captureKv.second;
                    if (
                        captureValue.isString() &&
                        captureValue.getString().size() == 1
                    ) {
                        captureStyles[key] = captureValue.getString()[0];
                    };
                };
            };
        };
    };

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

    highlightQuery.reset(
        ts_query_new(
            treeSitterLanguage,
            queryValue.c_str(),
            static_cast<uint32_t>(queryValue.size()),
            &errorOffset,
            &errorType
        )
    );

    if (!highlightQuery) {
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
            queryValue.size() - start,
            static_cast<std::size_t>(80)
        );
        std::cerr
            << "Query context: " << queryValue.substr(start, length) << std::endl
            << std::endl
        ;
        std::cerr << "\nFull query with error position:\n";

        for (std::size_t i = 0; i < queryValue.size(); ++i) {
            if (i == errorOffset) {
                std::cerr << "\n>>> ERROR HERE >>>\n";
            }

            std::cerr << queryValue[i];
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

    // Precompute styles for every query capture.
    const uint32_t captureCount = ts_query_capture_count(highlightQuery.get());

    queryCaptureStyles.resize(
        captureCount,
        DEFAULT_NODE_STYLE
    );

    for (uint32_t i = 0; i < captureCount; ++i) {
        uint32_t captureNameLength = 0;
        const char* captureName =
            ts_query_capture_name_for_id(
                highlightQuery.get(),
                i,
                &captureNameLength
            );
        if (!captureName) {
            continue;
        };
        const auto cit = captureStyles.find(
            CaptureName(captureName, captureNameLength)
        );
        if (cit != captureStyles.cend()) {
            queryCaptureStyles[i] = cit->second;
        };
    };

};

Language::Style Language::createStyle(
    Style style
) {
    return style;
};

Language::TreeSitterLanguage Language::getLanguage() const {
    return treeSitterLanguage;
};

const Language::CaptureStyles& Language::getCaptureStyles() const {
    return captureStyles;
};

std::size_t Language::getNumberOfStyles() const {
    return styleTable.size();
};

char Language::getCaptureStyle(
    const CaptureName& captureName
) const {
    const auto cit = captureStyles.find(captureName);
    if (cit != captureStyles.cend()) {
        return (*cit).second;
    };
    return DEFAULT_NODE_STYLE;
};

const Language::Style* Language::getStyleTable() const {
    return styleTable.data();
};

std::string Language::getHighlightStyles(
    int pos,
    int nInserted,
    int nDeleted,
    int nRestyled,
    const char* deletedText,
    const char* sourceCode,
    uint32_t sourceCodeLength
) {

    // Ignore callbacks that require no highlighting.
    if (nInserted == 0 && nDeleted == 0 && nRestyled == 0) {
        return {};
    };

    if (!sourceCode) {
        return {};
    };

    // Validate signed modification values.
    if (nInserted < 0 || nDeleted < 0) {
        return {};
    };

    const uint32_t sourceLength = sourceCodeLength;
    const uint32_t insertedLength = static_cast<uint32_t>(nInserted);
    const uint32_t deletedLength = static_cast<uint32_t>(nDeleted);

    const bool textModified =
        insertedLength != 0 || deletedLength != 0;

    // Incrementally update the syntax tree when text changes.
    if (textModified || !syntaxTree) {

        // Validate edit position.
        if (pos < 0) {
            return {};
        };

        const uint32_t editStart = static_cast<uint32_t>(pos);

        // Validate the modification against the new document.
        if (
            editStart > sourceLength ||
            insertedLength > sourceLength - editStart
        ) {
            return {};
        };

        // Reconstruct the previous document length.
        const uint64_t oldSourceLength =
            static_cast<uint64_t>(sourceLength)
            - insertedLength
            + deletedLength;

        // Validate the modification against the old document.
        if (
            editStart > oldSourceLength ||
            deletedLength > oldSourceLength - editStart ||
            oldSourceLength > UINT32_MAX
        ) {
            return {};
        };

        // Reuse the previous syntax tree when edit information is complete.
        TSTree* oldTree = nullptr;

        if (syntaxTree && (deletedLength == 0 || deletedText)) {

            // Calculate edit starting position.
            const TSPoint startPoint = helpers::advancePoint(
                {0, 0},
                sourceCode,
                editStart
            );

            // Calculate position before modification.
            const TSPoint oldEndPoint = deletedLength
                ? helpers::advancePoint(
                    startPoint,
                    deletedText,
                    deletedLength
                )
                : startPoint;

            // Calculate position after modification.
            const TSPoint newEndPoint = insertedLength
                ? helpers::advancePoint(
                    startPoint,
                    sourceCode + editStart,
                    insertedLength
                )
                : startPoint;

            // Describe the modification.
            const TSInputEdit edit = {
                editStart,
                editStart + deletedLength,
                editStart + insertedLength,
                startPoint,
                oldEndPoint,
                newEndPoint
            };

            // Edit the existing syntax tree.
            ts_tree_edit(syntaxTree.get(), &edit);

            oldTree = syntaxTree.get();

        };

        // Parse incrementally or perform a full parse.
        TSTree* newSyntaxTree = ts_parser_parse_string(
            parser.get(),
            oldTree,
            sourceCode,
            sourceLength
        );

        if (!newSyntaxTree) {
            syntaxTree.reset();
            return {};
        };

        // Replace the previous syntax tree.
        syntaxTree.reset(newSyntaxTree);

    };

    // Get syntax tree root.
    const TSNode rootNode = ts_tree_root_node(
        syntaxTree.get()
    );

    // Initialise the style buffer.
    std::string styles(
        sourceLength,
        DEFAULT_NODE_STYLE
    );

    // Execute the compiled highlighting query.
    ts_query_cursor_exec(
        queryCursor.get(),
        highlightQuery.get(),
        rootNode
    );

    TSQueryMatch match;
    uint32_t captureIndex;

    // Process query captures.
    while (
        ts_query_cursor_next_capture(
            queryCursor.get(),
            &match,
            &captureIndex
        )
    ) {

        const TSQueryCapture& capture =
            match.captures[captureIndex];

        // Retrieve the precomputed style.
        const uint32_t captureId = capture.index;

        if (captureId >= queryCaptureStyles.size()) {
            continue;
        };

        const char style = queryCaptureStyles[captureId];

        if (style == DEFAULT_NODE_STYLE) {
            continue;
        };

        // Retrieve captured source range.
        const uint32_t start = ts_node_start_byte(
            capture.node
        );

        const uint32_t end = ts_node_end_byte(
            capture.node
        );

        // Validate source range.
        if (start >= sourceLength || end <= start) {
            continue;
        };

        // Apply style.
        const uint32_t safeEnd = std::min(
            end,
            sourceLength
        );

        std::fill(
            styles.begin() + start,
            styles.begin() + safeEnd,
            style
        );

    };

    return styles;

};
