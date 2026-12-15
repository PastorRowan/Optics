
#include "MainWindow.h"
#include "indexing/TagsManager.h"

int main(int argc, char **argv) {

    TagsManager::init();

    Fl::background(25, 25, 25);

    // Main window
    MainWindow* mainWindow = new MainWindow(
        854,
        480,
        "Optics"
    );

    mainWindow->show(argc, argv);

    int result = Fl::run();

    TagsManager::shutdown();

    delete mainWindow;

    return result;

};
