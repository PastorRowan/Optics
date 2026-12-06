
#include "components/StatusBar.h"

StatusBar::StatusBar(int x, int y, int w, int h): Fl_Flex(x, y, w, h) {

    type(Fl_Flex::HORIZONTAL);
    box(FL_FLAT_BOX);
    color(FL_YELLOW);

    begin();

    end();

};
