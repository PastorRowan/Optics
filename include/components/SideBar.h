
#pragma once

#include <FL/Fl_Flex.H>
class Fl_Box;
class Fl_Tree;

class SideBar : public Fl_Flex {

    private:

        Fl_Flex* optionsFlex = nullptr;
        Fl_Box* optionsStrech = nullptr;
        Fl_Tree* tree = nullptr;

    protected:

    public:

        SideBar(int x, int y, int w, int h);

};
