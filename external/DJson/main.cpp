
#include "DJson.h"

#include <iostream>

int main() {

    const std::string json = R"(
{
    "name": "DJson",
    "version": 1,
    "enabled": true,
    "numbers": [10, 20, 30],
    "settings": {
        "fontSize": 14,
        "theme": "dark
        "
    }
}
    )";

    try {

        std::cout
            << std::endl
            << "Parsing Json document:" << std::endl
            << json
            << std::endl
        ;

        DJson::DJsonValue root = DJson::initParse(json);

        DJson::DJsonObject& object = root.getObject();

        std::cout
            << "Name: "
            << object.getKeyValues().at("name").getString()
            << std::endl
        ;

        std::cout
            << "Version: "
            << object.getKeyValues().at("version").getInt()
            << std::endl
        ;

        std::cout
            << "Enabled: "
            << std::boolalpha
            << object.getKeyValues().at("enabled").getBool()
            << std::endl
        ;

        // Test array
        const DJson::DJsonArray& numbers = object.getKeyValues().at("numbers").getArray();

        std::cout << "\nNumbers:\n";

        for (const DJson::DJsonValue& value : numbers.getValues()) {
            std::cout << value.getInt() << std::endl;
        }

        // Test nested object
        const DJson::DJsonObject& settings = object.getKeyValues().at("settings").getObject();

        std::cout
            << "\nSettings:\n"
            << "Font size: "
            << settings.getKeyValues().at("fontSize").getInt()
            << std::endl
            << "Theme: "
            << settings.getKeyValues().at("theme").getString()
            << std::endl
        ;

    } catch (const std::exception& exception) {
        std::cerr << "JSON Error: " << exception.what() << std::endl;
        return 1;
    };

    return 0;

};
