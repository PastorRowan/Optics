

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Pack.H>

int main(int argc, char **argv) {

    int WINDOW_START_WIDTH = 340;
    int WINDOW_START_HEIGHT = 180;

    // Main window
    Fl_Window* window = new Fl_Window(WINDOW_START_WIDTH, WINDOW_START_HEIGHT);

    // Central content
    Fl_Pack* centralContent = new Fl_Pack(0, 0, WINDOW_START_WIDTH, WINDOW_START_HEIGHT);
    centralContent->type(Fl_Pack::VERTICAL);
    centralContent->spacing(0);

    // Title label
    Fl_Box* title = new Fl_Box(0, 0, 70, 50, "Optics");
    title->box(FL_UP_BOX);

    centralContent->end();

    window->resizable(centralContent);

    window->end();
    window->show(argc, argv);
    return Fl::run();

};
