
#include <tree-sitter/api.h>
#include <string>

const TSLanguage* languages::getTreeSitterLanguage(const std::string& filePath) {

    size_t extension = filePath.find_last_of('.');

    if (extension == std::string::npos) {
        return nullptr;
    };

    std::string ext = filePath.substr(extension);

    if (ext == ".c") {
        return tree_sitter_c();
    };

    if (
        ext == ".cpp" ||
        ext == ".cc" ||
        ext == ".cxx" ||
        ext == ".hpp" ||
        ext == ".hh" ||
        ext == ".hxx"
    ) {
        return tree_sitter_cpp();
    };

    return nullptr;

};
