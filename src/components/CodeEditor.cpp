
#include "components/CodeEditor.h"

#include <string>

CodeEditor::CodeEditor(int x, int y, int w, int h): Fl_Text_Editor(x, y, w, h) {

    textcolor(FL_WHITE);
    textsize(14);
    linenumber_width(30);
    box(FL_FLAT_BOX);
    color(fl_rgb_color(0, 0, 0));

    textBuffer = new Fl_Text_Buffer();
    textBuffer->text(
        "#include <string>"
    );

    buffer(textBuffer);

    styleBuffer = new Fl_Text_Buffer();

    // One style character per source character
    std::string styles(textBuffer->length(), 'A');

    // Colour the first 8 characters (#include)
    for (int i = 0; i < 8; ++i) {
        styles[i] = 'B';
    };

    styleBuffer->text(styles.c_str());

    // Associate highlighting styles with the editor
    highlight_data(
        styleBuffer,
        styleTable,
        2,
        'A',
        nullptr,
        nullptr
    );

};

CodeEditor::~CodeEditor() {

    textBuffer->remove_modify_callback(textModifiedCallback, this);

    if (syntaxTree) {
        ts_tree_delete(syntaxTree);
    };

    if (parser) {
        ts_parser_delete(parser);
    };

    if (textBuffer) {
        delete textBuffer;
    };

    if (styleBuffer) {
        delete styleBuffer;
    };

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

    // Handle text modifications here.

};
