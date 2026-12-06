
#pragma once

class SideBar;
class CodeWorkspace;

#include <FL/Fl_Tile.H>

class Workspace : public Fl_Tile {
    
    private:

        SideBar* sideBar = nullptr;
        CodeWorkspace* codeWorkspace = nullptr;

    protected:

    public:

        Workspace(int x, int y, int w, int h);

};
