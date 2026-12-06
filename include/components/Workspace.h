
#pragma once

class SideBar;
class Editor;

#include <FL/Fl_Tile.H>

class Workspace : public Fl_Tile {
    
    private:

        SideBar* sideBar = nullptr;
        Editor* editor = nullptr;

    protected:

    public:

        Workspace(int x, int y, int w, int h);

};
