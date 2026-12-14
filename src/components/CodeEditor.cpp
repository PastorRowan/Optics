
#include "components/CodeEditor.h"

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
    const std::string& filePath
):
    Fl_Text_Editor(x, y, w, h),
    // language(std::move(languages::LanguageHighlighter::getHighlightStyles(filePath))),
    language(std::move(languages::LanguageHighlighter::getLanguageHighlighter("cpp_file.cpp"))),
    textBuffer(new Fl_Text_Buffer()),
    styleBuffer(new Fl_Text_Buffer()) {

    linenumber_width(30);
    box(FL_FLAT_BOX);
    color(fl_rgb_color(18, 19, 20));

    // Create FLTK text buffer
    textBuffer->add_modify_callback(
        textModifiedCallback,
        this
    );

    buffer(textBuffer.get());

    highlight_data(
        styleBuffer.get(),
        language.getStyleTable(),
        language.getNumberOfStyles(),
        language.DEFAULT_NODE_STYLE,
        nullptr,
        nullptr
    );

    std::cout
        << "Language ABI: " << ts_language_abi_version(language.getLanguage()) << std::endl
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

    // Detach the document buffer.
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

    char* sourceCode = textBuffer.get()->text();

    if (!sourceCode) {
        return;
    };

    const int sourceCodeLength = textBuffer->length();

    std::string styles = language.getHighlightStyles(
        pos,
        nInserted,
        nDeleted,
        nRestyled,
        deletedText,
        sourceCode,
        static_cast<uint32_t>(sourceCodeLength)
    );

    std::free(sourceCode);

    // Update the FLTK style buffer.
    styleBuffer->text(styles.c_str());

};
