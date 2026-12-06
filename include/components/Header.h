
#pragma once

#include <FL/Fl_Flex.H>

class Fl_Box;

class Header : public Fl_Flex {

    private:

        Fl_Box* title = nullptr;
        Fl_Box* stretch = nullptr;

    protected:

    public:

        Header(int x, int y, int w, int h);

};
