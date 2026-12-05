
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Flex.H>
#include <FL/Fl_Tile.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Tree.H>

#include <tuple>

struct Rect {

    int x;
    int y;
    int w;
    int h;

    std::tuple<int, int, int, int> toTuple() const {
        return { x, y, w, h };
    };

};

const int STATUS_BAR_RECT_HEIGHT = 40;

const Rect
    WINDOW_RECT = {
        .x = 0,
        .y = 0,
        .w = 854,
        .h = 480
    },
        CENTRAL_CONTENT_RECT = WINDOW_RECT,
            HEADER_RECT = {
                .x = 0,
                .y = 0,
                .w = WINDOW_RECT.w,
                .h = 40
            },
                TITLE_RECT = {
                    .x = 0,
                    .y = 0,
                    .w = 70,
                    .h = HEADER_RECT.h
                },
            BODY_RECT = {
                .x = 0,
                .y = HEADER_RECT.h,
                .w = WINDOW_RECT.w,
                .h = WINDOW_RECT.h - HEADER_RECT.h - STATUS_BAR_RECT_HEIGHT
            },
                SIDE_BAR_RECT = {
                    .x = 0,
                    .y = BODY_RECT.y,
                    .w = 250,
                    .h = BODY_RECT.h
                },
                    // Fl_Tree* tree = new Fl_Tree(OPTIONS_FLEX_WIDTH, 10, 250, 460);
                    TREE_RECT = {
                        .x = 40,
                        .y = SIDE_BAR_RECT.y,
                        .w = 200,
                        .h = SIDE_BAR_RECT.h
                    },
                EDITOR_RECT = {
                    .x = TREE_RECT.x,
                    .y = BODY_RECT.y,
                    .w = BODY_RECT.w - SIDE_BAR_RECT.w,
                    .h = BODY_RECT.h
                },
            STATUS_BAR_RECT = {
                .x = 0,
                .y = HEADER_RECT.h + BODY_RECT.h,
                .w = WINDOW_RECT.h,
                .h = STATUS_BAR_RECT_HEIGHT
            }
;

int main(int argc, char **argv) {

    Fl::background(25, 25, 25);

    // Main window
    Fl_Double_Window* window = new Fl_Double_Window(
        WINDOW_RECT.x,
        WINDOW_RECT.y,
        WINDOW_RECT.w,
        WINDOW_RECT.h
    );

    // Central content
    Fl_Flex* centralContentFlex = new Fl_Flex(
        CENTRAL_CONTENT_RECT.x,
        CENTRAL_CONTENT_RECT.y,
        CENTRAL_CONTENT_RECT.w,
        CENTRAL_CONTENT_RECT.h
    );
    centralContentFlex->type(Fl_Flex::VERTICAL);
    centralContentFlex->spacing(0);
    window->resizable(centralContentFlex);

    // Header
    Fl_Flex* headerFlex = new Fl_Flex(
        HEADER_RECT.x,
        HEADER_RECT.y,
        HEADER_RECT.w,
        HEADER_RECT.h
    );
    headerFlex->type(Fl_Flex::HORIZONTAL);
    centralContentFlex->fixed(headerFlex, HEADER_RECT.h);
    headerFlex->color(FL_RED);

    // Title label
    Fl_Box* title = new Fl_Box(
        TITLE_RECT.x,
        TITLE_RECT.y,
        TITLE_RECT.w,
        TITLE_RECT.h,
        "Optics"
    );
    title->box(FL_UP_BOX);
    title->color(fl_rgb_color(0, 0, 255));
    headerFlex->fixed(title, HEADER_RECT.h);

    // Strech widget in header
    Fl_Box* stretch = new Fl_Box(0, 0, 1, 1);
    stretch->box(FL_FLAT_BOX);
    stretch->color(FL_BLACK);
    headerFlex->resizable(stretch);

    headerFlex->end();

    // Body
    Fl_Tile* bodyTile = new Fl_Tile(
        BODY_RECT.x,
        BODY_RECT.y,
        BODY_RECT.w,
        BODY_RECT.h
    );
    bodyTile->box(FL_FLAT_BOX);
    bodyTile->color(FL_RED);
    centralContentFlex->resizable(bodyTile);

    // Side bar
    Fl_Flex* sideBarFlex = new Fl_Flex(
        SIDE_BAR_RECT.x,
        SIDE_BAR_RECT.y,
        SIDE_BAR_RECT.w,
        SIDE_BAR_RECT.h,
        Fl_Flex::HORIZONTAL
    );
    sideBarFlex->box(FL_FLAT_BOX);
    sideBarFlex->color(fl_rgb_color(0, 255, 0));

    /*
    // options
    const int OPTIONS_FLEX_Y = HEADER_FLEX_START_HEIGHT;
    const int OPTIONS_FLEX_WIDTH = 40;
    const int OPTIONS_FLEX_HEIGHT = BODY_START_HEIGHT;
    Fl_Flex* options = new Fl_Flex(0, OPTIONS_FLEX_Y, OPTIONS_FLEX_WIDTH, OPTIONS_FLEX_HEIGHT, Fl_Flex::VERTICAL);
    options->box(FL_FLAT_BOX);
    options->color(fl_rgb_color(0, 255, 255));
    sideBarFlex->fixed(options, OPTIONS_FLEX_WIDTH);

    Fl_Box* optionsStrech = new Fl_Box(0, 0, 0, 0);
    options->resizable(optionsStrech);

    options->end();
    */

    // File tree
    Fl_Tree* tree = new Fl_Tree(
        TREE_RECT.x,
        TREE_RECT.y,
        TREE_RECT.w,
        TREE_RECT.h
    );
    tree->add("Project");
    tree->add("Project/src");
    tree->add("Project/src/main.cpp");
    tree->add("Project/src/MainWindow.cpp");
    tree->add("Project/include");
    tree->add("Project/include/MainWindow.h");
    tree->add("Project/assets");
    tree->add("Project/CMakeLists.txt");
    tree->showroot(0);
    tree->selectmode(FL_TREE_SELECT_SINGLE);
    sideBarFlex->resizable(tree);

    tree->end();

    sideBarFlex->end();

    Fl_Flex* editorFlex = new Fl_Flex(
        EDITOR_RECT.x,
        EDITOR_RECT.y,
        EDITOR_RECT.w,
        EDITOR_RECT.h,
        Fl_Flex::VERTICAL
    );
    editorFlex->box(FL_FLAT_BOX);
    editorFlex->color(fl_rgb_color(0, 0, 255));

    /*

    const int TABS_STARTING_WIDTH = 0;
    const int TABS_STARTING_HEIGHT = 40;
    Fl_Tabs* tabs = new Fl_Tabs(0, 0, TABS_STARTING_WIDTH, TABS_STARTING_HEIGHT);
    tabs->box(FL_FLAT_BOX);
    tabs->color(FL_GREEN);
    editorFlex->fixed(tabs, TABS_STARTING_HEIGHT);

    tabs->end();

    const int FILE_LOCATION_BOX_WIDTH = 30;
    const int FILE_LOCATION_BOX_HEIGHT = 30;
    Fl_Box* fileLocationBox = new Fl_Box(0, 0, FILE_LOCATION_BOX_WIDTH, FILE_LOCATION_BOX_HEIGHT, "main.cpp");
    fileLocationBox->box(FL_FLAT_BOX);
    fileLocationBox->color(FL_YELLOW);
    editorFlex->fixed(fileLocationBox, FILE_LOCATION_BOX_HEIGHT);

    Fl_Box* textEditor = new Fl_Box(0, 0, 0, 0);
    textEditor->box(FL_FLAT_BOX);
    textEditor->color(fl_rgb_color(0, 0, 0));
    editorFlex->resizable(textEditor);
    */

    editorFlex->end();

    bodyTile->end();

    // Status bar
    Fl_Flex* statusBarFlex = new Fl_Flex(
        STATUS_BAR_RECT.x,
        STATUS_BAR_RECT.y,
        STATUS_BAR_RECT.w,
        STATUS_BAR_RECT.h
    );
    statusBarFlex->type(Fl_Flex::HORIZONTAL);
    statusBarFlex->box(FL_FLAT_BOX);
    statusBarFlex->color(FL_YELLOW);
    centralContentFlex->fixed(statusBarFlex, STATUS_BAR_RECT.h);

    statusBarFlex->end();

    centralContentFlex->end();

    window->end();
    window->show(argc, argv);

    sideBarFlex->redraw();

    int result = Fl::run();

    delete window;

    return result;

};
