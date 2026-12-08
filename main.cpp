
#include "MainWindow.h"

template <typename T>


int main(int argc, char **argv) {

    Fl::background(25, 25, 25);

    // Main window
    MainWindow* mainWindow = new MainWindow(
        854,
        480,
        "Optics"
    );

    mainWindow->show(argc, argv);

    int result = Fl::run();

    delete mainWindow;

    return result;

};
