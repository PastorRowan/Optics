
#include "components/CodeEditor.h"

#include "helpers.h"

#include <cstdlib>
#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <algorithm>

CodeEditor::CodeEditor(
    int x,
    int y,
    int w,
    int h,
    const LanguageConfig languageConfigP
):
    Fl_Text_Editor(x, y, w, h),
    languageConfig(languageConfigP) {

    linenumber_width(30);
    box(FL_FLAT_BOX);
    color(fl_rgb_color(18, 19, 20));

    // Create FLTK text buffer
    textBuffer = std::make_unique<Fl_Text_Buffer>();
    textBuffer->add_modify_callback(
        textModifiedCallback,
        this
    );

    buffer(textBuffer.get());

    styleBuffer = std::make_unique<Fl_Text_Buffer>();

    highlight_data(
        styleBuffer.get(),
        languageConfig.styleTable,
        languageConfig.getNumberOfStyles(),
        languageConfig.DEFAULT_NODE_STYLE,
        nullptr,
        nullptr
    );

    // Create Tree-sitter parser.
    parser.reset(ts_parser_new());

    if (!parser) {
        throw std::runtime_error("Failed to create Tree-sitter parser.");
    };

    if (!ts_parser_set_language(parser.get(), languageConfig.language)) {
        throw std::runtime_error("Failed to set C++ language.");
    };

    std::cout
        << "Language ABI: " << ts_language_abi_version(languageConfig.language) << std::endl
        << "Runtime ABI: " << TREE_SITTER_LANGUAGE_VERSION << std::endl
    ;

};

CodeEditor::~CodeEditor() {

    // Detach the buffer before its unique_ptr destroys it.
    if (textBuffer) {
        textBuffer->remove_modify_callback(
            textModifiedCallback,
            this
        );
    };

    buffer(nullptr);

};

void CodeEditor::textModifiedCallback(
    int pos,
    int nInserted,
    int nDeleted,
    int nRestyled,
    const char* deletedText,
    void* cbArg
) {

    CodeEditor* editor = static_cast<CodeEditor*>(cbArg);

    editor->onTextModify(
        pos,
        nInserted,
        nDeleted,
        nRestyled,
        deletedText
    );

};

void CodeEditor::onTextModify(
    int pos,
    int nInserted,
    int nDeleted,
    int nRestyled,
    const char* deletedText
) {

    // Ignore restyling callbacks that don't modify text.
    if (nInserted == 0 && nDeleted == 0) {
        return;
    };

    char* sourceCode = textBuffer->text();

    if (!sourceCode) {
        return;
    };

    const uint32_t sourceLength = static_cast<uint32_t>(textBuffer->length());

    // Validate signed modification values first.
    if (pos < 0 || nInserted < 0 || nDeleted < 0) {
        std::free(sourceCode);
        return;
    };

    const uint32_t editStart = static_cast<uint32_t>(pos);
    const uint32_t insertedLength = static_cast<uint32_t>(nInserted);
    const uint32_t deletedLength = static_cast<uint32_t>(nDeleted);

    // Validate the modification against the new document.
    if (
        editStart > sourceLength ||
        insertedLength > sourceLength - editStart
    ) {
        std::free(sourceCode);
        return;
    };

    // Reconstruct and validate the old document length.
    const uint64_t oldSourceLength = static_cast<uint64_t>(sourceLength) - insertedLength + deletedLength;

    if (
        editStart > oldSourceLength ||
        deletedLength > oldSourceLength - editStart
    ) {
        std::free(sourceCode);
        return;
    };

    std::cout
        << "Source length: " << sourceLength << std::endl
        << "Source code:" << std::endl
        << sourceCode << std::endl
    ;

    // Only reuse the previous tree when the edit information is complete.
    TSTree* oldTree = nullptr;

    if (syntaxTree && (deletedLength == 0 || deletedText)) {

        // Calculate the edit's starting position.
        TSPoint startPoint = helpers::advancePoint(
            {0, 0},
            sourceCode,
            editStart
        );

        // Calculate the position before the modification.
        TSPoint oldEndPoint = helpers::advancePoint(
            startPoint,
            deletedText,
            deletedLength
        );

        // Calculate the position after the modification.
        TSPoint newEndPoint = helpers::advancePoint(
            startPoint,
            sourceCode + editStart,
            insertedLength
        );

        TSInputEdit edit = {
            editStart,
            editStart + deletedLength,
            editStart + insertedLength,
            startPoint,
            oldEndPoint,
            newEndPoint
        };

        // Apply the edit to the existing syntax tree.
        ts_tree_edit(syntaxTree.get(), &edit);

        oldTree = syntaxTree.get();

    };

    // Parse using the edited previous tree, or perform a full parse.
    TSTree* newSyntaxTree = ts_parser_parse_string(
        parser.get(),
        oldTree,
        sourceCode,
        sourceLength
    );

    std::free(sourceCode);

    if (!newSyntaxTree) {
        syntaxTree.reset();
        return;
    };

    // Replace the previous syntax tree.
    syntaxTree.reset(newSyntaxTree);

    TSNode rootNode = ts_tree_root_node(syntaxTree.get());

    // Create a default style for every source byte.
    std::string styles(
        sourceLength,
        LanguageConfig::DEFAULT_NODE_STYLE
    );

    // Apply styles using the syntax tree.
    applyNodeStyles(rootNode, styles);

    // Update FLTK's style buffer.
    styleBuffer->text(styles.c_str());

    // Redraw the modified document.
    redisplay_range(0, sourceLength);

    char* string = ts_node_string(rootNode);
    if (string) {
        std::cout
            << "Syntax tree:" << std::endl
            << string << std::endl
        ;
        std::free(string);
    };

};

void CodeEditor::applyNodeStyles(TSNode node, std::string& styles) {

    const char* type = ts_node_type(node);
    const char style = languageConfig.getKeywordStyle(type);

    if (style != LanguageConfig::DEFAULT_NODE_STYLE) {
        const uint32_t start   = ts_node_start_byte(node);
        const uint32_t end     = ts_node_end_byte(node);
        const uint32_t safeEnd = std::min(end, (uint32_t)styles.size());
        if (start < safeEnd) {
            std::fill(styles.begin() + start, styles.begin() + safeEnd, style);
        };
    };

    const uint32_t childCount = ts_node_child_count(node);
    for (uint32_t i = 0; i < childCount; ++i) {
        applyNodeStyles(ts_node_child(node, i), styles);
    };

};
