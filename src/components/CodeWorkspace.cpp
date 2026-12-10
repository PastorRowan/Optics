
#include "components/CodeWorkspace.h"
#include "components/CodeEditor.h"
#include "languages/CppLanguage.h"

#include <FL/Fl_Tabs.H>
#include <FL/Fl_Box.H>

CodeWorkspace::CodeWorkspace(int x, int y, int w, int h): Fl_Flex(x, y, w, h) {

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

    codeEditor = new CodeEditor(
        0,
        0,
        w,
        0,
        Language(
            DEFAULT_CPP_TS_LANGUAGE,
            DEFAULT_CPP_LANGUAGE_CONFIG_JSON
        )
    );
    resizable(codeEditor);

    end();

};
