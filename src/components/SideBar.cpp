
#include "components/SideBar.h"

#include <FL/Fl_Box.H>
#include <FL/Fl_Tree.H>

SideBar::SideBar(int x, int y, int w, int h): Fl_Flex(x, y, w, h) {

    type(Fl_Flex::HORIZONTAL);
    box(FL_FLAT_BOX);
    color(fl_rgb_color(0, 255, 0));

    begin();

    // Options
    optionsFlex = new Fl_Flex(
        0,
        0,
        40,
        h,
        Fl_Flex::VERTICAL
    );
    optionsFlex->box(FL_FLAT_BOX);
    optionsFlex->color(fl_rgb_color(0, 255, 255));
    fixed(optionsFlex, optionsFlex->w());

    optionsFlex->begin();

    Fl_Box* optionsStrech = new Fl_Box(0, 0, 0, 0);
    optionsFlex->resizable(optionsStrech);

    optionsFlex->end();

    // File tree
    tree = new Fl_Tree(
        optionsFlex->w(),
        0,
        w - optionsFlex->w(),
        h
    );

    tree->begin();
    tree->add("Project");
    tree->add("Project/src");
    tree->add("Project/src/main.cpp");
    tree->add("Project/src/MainWindow.cpp");
    tree->add("Project/include");
    tree->add("Project/include/MainWindow.h");
    tree->add("Project/assets");
    tree->add("Project/CMakeLists.txt");
    tree->showroot(0);
    tree->selectmode(FL_TREE_SELECT_SINGLE);
    resizable(tree);

    tree->end();

    end();

};
