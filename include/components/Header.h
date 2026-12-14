
#pragma once

#include <FL/Fl_Flex.H>
#include <string>

class Fl_Box;
class Fl_Button;

class Header : public Fl_Flex {

    private:

        Fl_Box* title = nullptr;
        Fl_Button* openFolder = nullptr;
        Fl_Box* stretch = nullptr;

        std::string openProjectFolder();

    protected:

    public:

        Header(int x, int y, int w, int h);

};
