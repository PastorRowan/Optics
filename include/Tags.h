
#pragma once

#include <string>
#include <vector>
#include <cstdint>

struct Tag {

    std::string name;
    std::string kind;
    std::string scope;
    std::string filePath;
    uint32_t line;
    uint32_t column;

    std::string toString() const;

};

class Tags : public std::vector<Tag> {

    public:

        std::string toString() const;

};
