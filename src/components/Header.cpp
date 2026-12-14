
#include "components/Header.h"
#include "dialogues/chooseFolderDialogue.h"
#include "indexing/TagsManager.h"

#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <iostream>

std::string Header::openProjectFolder() {
    std::string folder = dialogues::chooseFolderDialogue();
    return folder;
};

Header::Header(int x, int y, int w, int h): Fl_Flex(x, y, w, h, Fl_Flex::HORIZONTAL) {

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

    openFolder = new Fl_Button(title->x() + title->w(), y, 100, h, "Open Folder");
    openFolder->callback([](Fl_Widget* widget, void* data) -> void {
        Header* header = static_cast<Header*>(data);
        std::string projectFolder = header->openProjectFolder();
        std::cout
            << "TagsManager::tagsToString():" << std::endl
            << TagsManager::tagsToString() << std::endl
        ;
        if (!projectFolder.empty()) {
            TagsManager::registerProjectFolderWatcher(projectFolder);
        };
    }, this);

    stretch = new Fl_Box(
        title->x() + title->w(),
        y,
        w - title->w(),
        h
    );
    resizable(stretch);

    end();

};
