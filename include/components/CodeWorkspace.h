
#pragma once

#include <FL/Fl_Flex.H>

class Fl_Box;
class Fl_Tabs;
class CodeEditor;

class CodeWorkspace : public Fl_Flex {

    private:

        Fl_Tabs* tabs = nullptr;
        Fl_Box* fileLocation = nullptr;
        CodeEditor* codeEditor = nullptr;

    protected:

    public:

        CodeWorkspace(int x, int y, int w, int h);

};
