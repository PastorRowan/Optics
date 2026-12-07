
#pragma once

#include <FL/Fl_Text_Editor.H>

#include <tree_sitter/api.h>

#include <memory>

#include <string>

class CodeEditor : public Fl_Text_Editor {

    private:

        std::unique_ptr<Fl_Text_Buffer> textBuffer;
        std::unique_ptr<Fl_Text_Buffer> styleBuffer;

        std::unique_ptr<TSParser, decltype(&ts_parser_delete)> parser{nullptr, ts_parser_delete};

        std::unique_ptr<TSTree, decltype(&ts_tree_delete)> syntaxTree{nullptr, ts_tree_delete};

        // Syntax highlighting styles
        inline static const Fl_Text_Editor::Style_Table_Entry styleTable[] = {
            { fl_rgb_color(212, 212, 212), FL_COURIER, 15 }, // A - Default
            { fl_rgb_color(86, 156, 214),  FL_COURIER, 15 }, // B - Keywords
            { fl_rgb_color(78, 201, 176),  FL_COURIER, 15 }, // C - Types
            { fl_rgb_color(206, 145, 120), FL_COURIER, 15 }, // D - Strings
            { fl_rgb_color(106, 153, 85),  FL_COURIER, 15 }, // E - Comments
            { fl_rgb_color(181, 206, 168), FL_COURIER, 15 }, // F - Numbers
            { fl_rgb_color(220, 220, 170), FL_COURIER, 15 }, // G - Functions
            { fl_rgb_color(156, 220, 254), FL_COURIER, 15 }, // H - Variables
            { fl_rgb_color(197, 134, 192), FL_COURIER, 15 }  // I - Preprocessor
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

        void applyNodeStyles(
            TSNode node,
            std::string& styles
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
