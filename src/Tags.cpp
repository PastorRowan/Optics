
#include "Tags.h"

std::string Tag::toString() const {
    return name + "\t" +
           kind + "\t" +
           scope + "\t" +
           filePath + "\t" +
           std::to_string(line) + "\t" +
           std::to_string(column);
};

std::string Tags::toString() const {
    std::string resultString;
    for (const Tag& tag : *this) {
        resultString += tag.toString() + '\n';
    };
    return resultString;
};
