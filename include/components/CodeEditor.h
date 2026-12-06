
#pragma once

#include <FL/Fl_Text_Editor.H>

#include <tree_sitter/api.h>

class CodeEditor : public Fl_Text_Editor {

    private:

        Fl_Text_Buffer* textBuffer = nullptr;
        Fl_Text_Buffer* styleBuffer = nullptr;

        TSParser* parser = nullptr;
        TSTree* syntaxTree = nullptr;

        // Syntax highlighting styles
        inline static const Fl_Text_Editor::Style_Table_Entry styleTable[] = {
            { FL_WHITE,                    FL_COURIER, 15 }, // A - Default
            { fl_rgb_color(86, 156, 214),  FL_COURIER, 15 }, // B - Keywords
            { fl_rgb_color(78, 201, 176),  FL_COURIER, 15 }, // C - Types
            { fl_rgb_color(206, 145, 120), FL_COURIER, 15 }, // D - Strings
            { fl_rgb_color(106, 153, 85),  FL_COURIER, 15 }, // E - Comments
            { fl_rgb_color(181, 206, 168), FL_COURIER, 15 }  // F - Numbers
        };

        // Text modification callback
        static void textModifiedCallback(
            int pos,
            int nInserted,
            int nDeleted,
            int nRestyled,
            const char* deletedText,
            void* cbArg
        );

    protected:

        virtual void onTextModify(
            int pos,
            int nInserted,
            int nDeleted,
            int nRestyled,
            const char* deletedText
        );

    public:

        CodeEditor(int x, int y, int w, int h);
        ~CodeEditor() override;

};
