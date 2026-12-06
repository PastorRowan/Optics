
#include "components/Header.h"

#include <FL/Fl_Box.H>

Header::Header(int x, int y, int w, int h): Fl_Flex(x, y, w, h) {

    begin();

    title = new Fl_Box(
        x,
        y,
        40,
        h,
        "Optics"
    );
    title->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    fixed(title, title->w());

    stretch = new Fl_Box(
        title->x() + title->w(),
        y,
        w - title->w(),
        h
    );
    resizable(stretch);

    end();

};
