
#include "helpers.h"

#include <FL/platform.H>
#include <FL/fl_draw.H>
#include <FL/Fl_Widget.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Flex.H>
#include <tree_sitter/api.h>

#include <stdexcept>
#include <iostream>

/*
template <helpers::FlWidget T>
Fl_Widget* helpers::flexHorizontalWidgetHelper(int w) {
    T* widget = new T(0, 0, w, 0);
    if (flex->type() != Fl_Flex::HORIZONTAL) {
        throw std::invalid_argument("flex horizontal helper must receive a horizontal flex widget");
    };
    Fl_Widget* const* childrenArray = flex->array();
    const int childrenArraySize = flex->children();
    Fl_Widget* child = nullptr;
    int calculatedX = flex->x();
    for (unsigned int i = 0; i < childrenArraySize; ++i) {
        calculatedX += (i >= 1 ? flex->spacing() : 0);
        child = childrenArray[i];
        child->resize(
            calculatedX,
            flex->y(),
            child->w(),
            flex->h()
        );
        calculatedX += child->w();
        std::cout
            << "Index: " << i << std::endl
            << "currentChild.x(): " << child->x() << std::endl
            << "currentChild.y(): " << child->y() << std::endl
            << "currentChild.w(): " << child->w() << std::endl
            << "currentChild.h(): " << child->h() << std::endl
        ;
    };
};

void helpers::flexHorizontalHelper(Fl_Flex* flex) {
    if (flex->type() != Fl_Flex::HORIZONTAL) {
        throw std::invalid_argument("flex horizontal helper must receive a horizontal flex widget");
    };
    Fl_Widget* const* childrenArray = flex->array();
    const int childrenArraySize = flex->children();
    Fl_Widget* child = nullptr;
    int calculatedX = flex->x();
    for (unsigned int i = 0; i < childrenArraySize; ++i) {
        calculatedX += (i >= 1 ? flex->spacing() : 0);
        child = childrenArray[i];
        child->resize(
            calculatedX,
            flex->y(),
            child->w(),
            flex->h()
        );
        calculatedX += child->w();
        std::cout
            << "Index: " << i << std::endl
            << "currentChild.x(): " << child->x() << std::endl
            << "currentChild.y(): " << child->y() << std::endl
            << "currentChild.w(): " << child->w() << std::endl
            << "currentChild.h(): " << child->h() << std::endl
        ;
    };
};

template <helpers::FlWidget T>
Fl_Widget* helpers::flexVerticalWidgetHelper(int h) {
    return new T(0, 0, 0, h);
};

void helpers::flexVerticalHelper(Fl_Flex* flex) {
    if (flex->type() != Fl_Flex::VERTICAL) {
        throw std::invalid_argument("flex vertical helper must receive a vertical flex widget");
    };
    Fl_Widget* const* childrenArray = flex->array();
    Fl_Widget* currentChild = nullptr;
    for (unsigned int i = 0; i < flex->children(); ++i) {
        currentChild = childrenArray[i];
        std::cout
            << "Index: " << i << std::endl
            << "currentChild.w(): " << currentChild->w() << std::endl
            << "currentChild.h(): " << currentChild->h() << std::endl
        ;
    };
};
*/

Fl_Color helpers::parseFlColor(const char* hex) {
    uchar r, g, b;
    if (!fl_parse_color(hex, r, g, b))
        return FL_BLACK;
    return fl_rgb_color(r, g, b);
};

int helpers::parentx() {
    Fl_Group* parent = Fl_Group::current();
    if (parent == nullptr) {
        throw std::logic_error("Cannot get parent Y coordinate: no current FLTK group.");
    };
    return parent->x();
};

int helpers::parenty() {
    Fl_Group* parent = Fl_Group::current();
    if (parent == nullptr) {
        throw std::logic_error("Cannot get parent Y coordinate: no current FLTK group.");
    };
    return parent->y();
};

int helpers::parentw() {
    Fl_Group* parent = Fl_Group::current();
    if (parent == nullptr) {
        throw std::logic_error("Cannot get parent width: no current FLTK group.");
    };
    return parent->w();
};

int helpers::parenth() {
    Fl_Group* parent = Fl_Group::current();
    if (parent == nullptr) {
        throw std::logic_error("Cannot get parent height: no current FLTK group.");
    };
    return parent->h();
};

TSPoint helpers::advancePoint(
    TSPoint point,
    const char* text,
    std::size_t length
) {
    for (size_t i = 0; i < length; ++i) {
        if (text[i] == '\n') {
            ++point.row;
            point.column = 0;
        } else {
            ++point.column;
        };
    };
    return point;
};
