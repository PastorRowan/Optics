
#include "components/Editor.h"

#include <FL/Fl_Tabs.H>
#include <FL/Fl_Box.H>
#include <string>

Editor::Editor(int x, int y, int w, int h): Fl_Flex(x, y, w, h) {

    type(Fl_Flex::VERTICAL);
    box(FL_FLAT_BOX);
    color(fl_rgb_color(0, 0, 255));

    begin();

    tabs = new Fl_Tabs(
        x,
        y,
        w,
        40
    );
    tabs->box(FL_FLAT_BOX);
    tabs->color(FL_GREEN);
    fixed(tabs, tabs->h());

    tabs->end();

    fileLocation = new Fl_Box(
        x,
        tabs->y() + tabs->h(),
        w,
        40,
        "main.cpp"
    );
    fileLocation->box(FL_FLAT_BOX);
    fileLocation->color(FL_YELLOW);
    fixed(fileLocation, fileLocation->h());

    textEditor = new Fl_Text_Editor(
        0,
        0,
        w,
        0
    );
    textEditor->textcolor(FL_WHITE);
    textEditor->textsize(14);
    textEditor->box(FL_FLAT_BOX);
    textEditor->color(fl_rgb_color(0, 0, 0));
    resizable(textEditor);

    textBuffer = new Fl_Text_Buffer();
    textBuffer->text(
        "#include <string>"
    );

    textEditor->buffer(textBuffer);

    styleBuffer = new Fl_Text_Buffer();

    // One style character per source character
    std::string styles(textBuffer->length(), 'A');

    // Colour the first 8 characters (#include)
    for (int i = 0; i < 8; ++i) {
        styles[i] = 'B';
    };

    styleBuffer->text(styles.c_str());

    // Associate highlighting styles with the editor
    textEditor->highlight_data(
        styleBuffer,
        styleTable,
        2,
        'A',
        nullptr,
        nullptr
    );

    end();

};
