

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Flex.H>
#include <FL/Fl_Tile.H>
#include <FL/Fl_Tabs.H>

int main(int argc, char **argv) {

    // Main window
    const int WINDOW_START_WIDTH = 854;
    const int WINDOW_START_HEIGHT = 480;
    Fl_Window* window = new Fl_Window(WINDOW_START_WIDTH, WINDOW_START_HEIGHT);

    // Central content
    const int CENTRAL_CONTENT_FLEX_START_WIDTH = WINDOW_START_WIDTH;
    const int CENTRAL_CONTENT_FLEX_START_HEIGHT = WINDOW_START_HEIGHT;
    Fl_Flex* centralContentFlex = new Fl_Flex(0, 0, CENTRAL_CONTENT_FLEX_START_WIDTH, CENTRAL_CONTENT_FLEX_START_HEIGHT);
    centralContentFlex->type(Fl_Flex::VERTICAL);
    centralContentFlex->spacing(0);
    window->resizable(centralContentFlex);

    // Header
    const int HEADER_FLEX_START_WIDTH = WINDOW_START_WIDTH;
    const int HEADER_FLEX_START_HEIGHT = 40;
    Fl_Flex* headerFlex = new Fl_Flex(0, 0, HEADER_FLEX_START_WIDTH, HEADER_FLEX_START_HEIGHT);
    headerFlex->type(Fl_Flex::HORIZONTAL);
    centralContentFlex->fixed(headerFlex, HEADER_FLEX_START_HEIGHT);
    headerFlex->color(FL_RED);

    // Title label
    Fl_Box* title = new Fl_Box(0, 0, 70, HEADER_FLEX_START_HEIGHT, "Optics");
    title->box(FL_UP_BOX);
    headerFlex->fixed(title, HEADER_FLEX_START_HEIGHT);

    // Strech widget in header
    Fl_Box* stretch = new Fl_Box(0, 0, 1, 1);
    headerFlex->resizable(stretch);

    headerFlex->end();

    // Body
    // const int BODY_START_WIDTH = 0;
    // const int BODY_START_HEIGHT = 0;
    Fl_Tile* bodyTile = new Fl_Tile(0, 0, 0, 0);
    bodyTile->box(FL_FLAT_BOX);
    bodyTile->color(FL_RED);
    centralContentFlex->resizable(bodyTile);
    

    // File explorer
    Fl_Flex* sideBarFlex = new Fl_Flex(0, 0, 0, 0);
    sideBarFlex->type(Fl_Flex::HORIZONTAL);
    bodyTile->resizable(sideBarFlex);
    sideBarFlex->color(FL_BLACK);

    sideBarFlex->end();

    Fl_Flex* editorFlex = new Fl_Flex(0, 0, 0, 0);
    editorFlex->type(Fl_Flex::VERTICAL);
    bodyTile->resizable(editorFlex);

    const int TABS_STARTING_WIDTH = 0;
    const int TABS_STARTING_HEIGHT = 40;
    Fl_Tabs* tabs = new Fl_Tabs(0, 0, TABS_STARTING_WIDTH, TABS_STARTING_HEIGHT);
    editorFlex->fixed(tabs, TABS_STARTING_HEIGHT);
    tabs->color(FL_GREEN);

    const int FILE_LOCATION_BOX_WIDTH = 30;
    const int FILE_LOCATION_BOX_HEIGHT = 30;
    Fl_Box* fileLocationBox = new Fl_Box(0, 0, FILE_LOCATION_BOX_WIDTH, FILE_LOCATION_BOX_HEIGHT, "");
    editorFlex->fixed(fileLocationBox, FILE_LOCATION_BOX_HEIGHT);
    fileLocationBox->color(FL_YELLOW);

    editorFlex->end();

    // Status bar
    const int STATUS_BAR_FLEX_START_WIDTH = WINDOW_START_WIDTH;
    const int STATUS_BAR_FLEX_START_HEIGHT = 40;
    Fl_Flex* statusBarFlex = new Fl_Flex(0, 0, STATUS_BAR_FLEX_START_WIDTH, STATUS_BAR_FLEX_START_HEIGHT);
    centralContentFlex->fixed(statusBarFlex, STATUS_BAR_FLEX_START_HEIGHT);
    statusBarFlex->color(FL_BLUE);

    centralContentFlex->end();

    window->end();
    window->show(argc, argv);

    int result = Fl::run();

    delete window;

    return result;

};
