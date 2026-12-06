
#pragma once

#include <FL/Fl_Flex.H>
#include <FL/Fl_Text_Editor.H>

class Fl_Box;
class Fl_Tabs;
class Fl_Text_Buffer;

class Editor : public Fl_Flex {

    private:

        Fl_Box* fileLocation = nullptr;
        Fl_Tabs* tabs = nullptr;
        Fl_Text_Editor* textEditor = nullptr;
        Fl_Text_Buffer* textBuffer = nullptr;
        Fl_Text_Buffer* styleBuffer = nullptr;

        // Syntax highlighting styles
        inline static const Fl_Text_Editor::Style_Table_Entry styleTable[] = {
            { FL_WHITE,                    FL_COURIER, 15 }, // A - Default
            { fl_rgb_color(86, 156, 214),  FL_COURIER, 15 }, // B - Keywords
            { fl_rgb_color(78, 201, 176),  FL_COURIER, 15 }, // C - Types
            { fl_rgb_color(206, 145, 120), FL_COURIER, 15 }, // D - Strings
            { fl_rgb_color(106, 153, 85),  FL_COURIER, 15 }, // E - Comments
            { fl_rgb_color(181, 206, 168), FL_COURIER, 15 }  // F - Numbers
        };

    protected:

    public:

        Editor(int x, int y, int w, int h);

};
