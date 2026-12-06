
#include "components/Workspace.h"
#include "components/SideBar.h"
#include "components/CodeWorkspace.h"

Workspace::Workspace(int x, int y, int w, int h): Fl_Tile(x, y, w, h) {

    box(FL_FLAT_BOX);
    color(FL_RED);

    begin();

    // Side bar
    sideBar = new SideBar(
        0,
        0,
        250,
        h
    );

    codeWorkspace = new CodeWorkspace(
        sideBar->w(),
        y,
        w - sideBar->w(),
        h
    );

    end();

};
