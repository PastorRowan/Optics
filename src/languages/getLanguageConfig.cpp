
#include "languages/getLanguageConfig.h"
#include "languages/CLanguage.h"
#include "languages/CppLanguage.h"

#include <string>

languages::LanguageConfig languages::getLanguageConfig(
    const std::string& filePath
) {

    size_t dot = filePath.find_last_of('.');

    std::string extension = (dot != std::string::npos ? filePath.substr(dot) : "");

    if (extension == ".c") {
        return languages::DEFAULT_C_LANGUAGE_CONFIG;
    } else if (
        extension == ".cpp" ||
        extension == ".hpp" ||
        extension == ".cc" ||
        extension == ".cxx" ||
        extension == ".hh" ||
        extension == ".hxx"
    ) {
        return languages::DEFAULT_CPP_LANGUAGE_CONFIG;
    } else if (extension == ".h") {

    };

    return languages::DEFAULT_CPP_LANGUAGE_CONFIG;

};
