
#include "MainWindow.h"
#include "components/Header.h"
#include "components/Workspace.h"
#include "components/StatusBar.h"

#include <FL/Fl_Flex.H>

MainWindow::MainWindow(int w, int h, const char* l): Fl_Double_Window(w, h, l) {

    const int STATUS_BAR_HEIGHT = 40;

    begin();

    // Central content
    centralContent = new Fl_Flex(
        0,
        0,
        w,
        h,
        Fl_Flex::VERTICAL
    );
    centralContent->spacing(0);
    resizable(centralContent);

    centralContent->begin();

    // Header
    header = new Header(
        0,
        0,
        centralContent->w(),
        40
    );
    centralContent->fixed(header, header->h());

    workspace = new Workspace(
        0,
        0,
        centralContent->w(),
        centralContent->h() - header->h() - STATUS_BAR_HEIGHT
    );
    centralContent->resizable(workspace);

    statusBar = new StatusBar(
        0,
        0,
        centralContent->w(),
        STATUS_BAR_HEIGHT
    );
    centralContent->fixed(statusBar, statusBar->h());

    centralContent->end();

    end();

};
