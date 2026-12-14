
#pragma once

#include "languages/LanguageHighlighter.h"

#include <FL/Fl_Text_Editor.H>
#include <tree_sitter/api.h>
#include <memory>
#include <string>

class CodeEditor : public Fl_Text_Editor {

    private:

        languages::LanguageHighlighter language;

        std::unique_ptr<Fl_Text_Buffer> textBuffer;
        std::unique_ptr<Fl_Text_Buffer> styleBuffer;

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

        void onTextModify(
            int pos,
            int nInserted,
            int nDeleted,
            int nRestyled,
            const char* deletedText
        );

    public:

        CodeEditor(
            int x,
            int y,
            int w,
            int h,
            const std::string& filePath
        );

        ~CodeEditor() override;

};
