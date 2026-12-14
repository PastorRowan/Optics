#include "dialogues/chooseFolderDialogue.h"

#include <string>
#include <FL/Fl_Native_File_Chooser.H>
#include <iostream>

std::string dialogues::chooseFolderDialogue(
    const char* title
) {

    // Create folder chooser.
    Fl_Native_File_Chooser folderChooser;

    folderChooser.title(title);
    folderChooser.type(Fl_Native_File_Chooser::BROWSE_DIRECTORY);
    folderChooser.options(Fl_Native_File_Chooser::NEW_FOLDER);

    // Show folder chooser.
    int result = folderChooser.show();

    if (result == 0) {

        const char* filename = folderChooser.filename();

        if (filename) {
            std::cout << "Selected folder: " << filename << std::endl;
            return filename;
        };

    } else if (result == -1) {
        std::cerr << "Folder chooser error: " << folderChooser.errmsg() << std::endl;
    };

    return "";

};
