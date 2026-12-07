
#pragma once

#include <cstddef>

class Fl_Widget;
class Fl_Flex;
class TSPoint;

namespace helpers {

    /*

    template <typename T>
    concept FlWidget = std::derived_from<T, Fl_Widget>;

    template <FlWidget T>
    Fl_Widget* flexHorizontalWidgetHelper(int w);

    void flexHorizontalHelper(Fl_Flex* flex);

    template <FlWidget T>
    Fl_Widget* flexVerticalWidgetHelper(int h);

    void flexVerticalHelper(Fl_Flex* flex);

    */

    int parentx();

    int parenty();

    int parentw();

    int parenth();

    TSPoint advancePoint(
        TSPoint point,
        const char* text,
        std::size_t length
    );

};
