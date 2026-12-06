
#pragma once

#include <FL/Fl_Double_Window.H>

class Fl_Flex;
class Header;
class Workspace;
class StatusBar;

class MainWindow : public Fl_Double_Window {

    private:

        Fl_Flex* centralContent = nullptr;
        Header* header = nullptr;
        Workspace* workspace = nullptr;
        StatusBar* statusBar = nullptr;

    protected:

    public:

        MainWindow(int w, int h, const char* l = 0);

};
