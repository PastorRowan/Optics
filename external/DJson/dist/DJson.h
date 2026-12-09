/*
    DJson - Amalgamated Header
*/


#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace DJson {

    class DJsonObject;
    class DJsonArray;

    enum Type {
        OBJECT,
        ARRAY,
        STRING,
        INT,
        BOOL
    };

    class DJsonValue {

        private:

            Type type = Type::INT;

            union {
                bool boolean;
                int integer = 0;
                std::string* string;
                DJsonObject* object;
                DJsonArray* array;
            };

            void clear();

        protected:

        public:

            DJsonValue(DJsonObject* objectP);
            DJsonValue(DJsonArray* arrayP);
            DJsonValue(std::string* stringP);
            DJsonValue(int integerP);
            DJsonValue(bool booleanP);
            DJsonValue();
            DJsonValue(DJsonValue&& other) noexcept;
            DJsonValue(const DJsonValue&) = delete;

            DJsonValue& operator=(const DJsonValue&) = delete;
            DJsonValue& operator=(DJsonValue&& other) noexcept;

            ~DJsonValue();

            Type getType() const;

            bool isObject() const;

            bool isArray() const;

            bool isString() const;

            bool isInt() const;

            bool isBool() const;

            bool& getBool();

            int& getInt();

            std::string& getString();

            DJsonObject& getObject();

            DJsonArray& getArray();

            const bool& getBool() const;

            const int& getInt() const;

            const std::string& getString() const;

            const DJsonObject& getObject() const;

            const DJsonArray& getArray() const;

            void setValue(bool newBoolean);

            void setValue(int newInteger);

            void setValue(const char* newString);

            void setValue(const std::string& newString);

            void setValue(DJsonObject* newObject);

            void setValue(DJsonArray* newArray);

    };

    class DJsonObject {

        private:

            typedef std::string Key;
            typedef std::unordered_map<Key, DJsonValue> KeyValues;

            KeyValues keyValues = {};

        protected:

        public:

            DJsonObject() = default;
            DJsonObject(const DJsonObject&) = delete;
            DJsonObject(DJsonObject&&) noexcept = default;

            DJsonObject& operator=(const DJsonObject&) = delete;
            DJsonObject& operator=(DJsonObject&&) noexcept = default;

            const KeyValues& getKeyValues() const;

            void addKeyValue(Key key, DJsonValue value);

    };

    class DJsonArray {

        private:

            typedef std::vector<DJsonValue> Values;

            Values values = {};

        protected:

        public:

            DJsonArray() = default;
            DJsonArray(const DJsonArray&) = delete;
            DJsonArray(DJsonArray&&) noexcept = default;

            DJsonArray& operator=(const DJsonArray&) = delete;
            DJsonArray& operator=(DJsonArray&&) noexcept = default;

            const Values& getValues() const;

            void pushBackValue(DJsonValue value);

    };

    void skipWhitespace(
        const std::string& str,
        int& index
    );

    std::string parseString(
        const std::string& str,
        int& index
    );

    std::string parseStringKey(
        const std::string& str,
        int& index
    );

    DJsonValue parseStringValue(
        const std::string& str,
        int& index
    );

    DJsonValue parseIntegerValue(
        const std::string& jsonInteger,
        int& index
    );

    DJsonValue parseBoolValue(
        const std::string& jsonBool,
        int& index
    );

    DJsonValue parseObject(
        const std::string& jsonObject,
        int& index
    );

    DJsonValue parseArray(
        const std::string& jsonArray,
        int& index
    );

    DJsonValue parseValue(
        const std::string& json,
        int& index
    );

    DJsonValue initParse(
        const std::string& json
    );

};


/* Implementation */




#include <cstring>
#include <stdexcept>

void DJson::DJsonValue::clear() {
    switch (type) {
        case STRING: delete string; break;
        case OBJECT: delete object; break;
        case ARRAY:  delete array; break;
        default: break;
    };
    type = Type::INT;
    integer = 0;
};

DJson::DJsonValue::DJsonValue(DJsonObject* objectP):
    type(Type::OBJECT),
    object(objectP) {
    
};

DJson::DJsonValue::DJsonValue(DJsonArray* arrayP):
    type(Type::ARRAY),
    array(arrayP) {
    
};

DJson::DJsonValue::DJsonValue(std::string* stringP):
    type(Type::STRING),
    string(stringP) {
    
};

DJson::DJsonValue::DJsonValue(int integerP):
    type(Type::INT),
    integer(integerP) {

};

DJson::DJsonValue::DJsonValue(bool booleanP):
    type(Type::BOOL),
    boolean(booleanP) {

};

DJson::DJsonValue::DJsonValue():
    type(Type::INT),
    integer(0) {
    
};

DJson::DJsonValue::DJsonValue(DJsonValue&& other) noexcept:
    type(other.type) {

    switch (type) {
        case BOOL:   boolean = other.boolean; break;
        case INT:    integer = other.integer; break;
        case STRING: string = other.string; break;
        case OBJECT: object = other.object; break;
        case ARRAY:  array = other.array; break;
    }

    other.type = INT;
    other.integer = 0;

};

DJson::DJsonValue& DJson::DJsonValue::operator=(DJsonValue&& other) noexcept {
    if (this == &other) {
        return *this;
    };
    clear();
    type = other.type;
    switch (type) {
        case BOOL:   boolean = other.boolean; break;
        case INT:    integer = other.integer; break;
        case STRING: string = other.string; break;
        case OBJECT: object = other.object; break;
        case ARRAY:  array = other.array; break;
    };
    other.type = INT;
    other.integer = 0;
    return *this;
};

DJson::DJsonValue::~DJsonValue() {
    clear();
};

DJson::Type DJson::DJsonValue::getType() const {
    return type;
};

bool DJson::DJsonValue::isObject() const {
    return type == DJson::Type::OBJECT;
};

bool DJson::DJsonValue::isArray() const {
    return type == DJson::Type::ARRAY;
};

bool DJson::DJsonValue::isString() const {
    return type == DJson::Type::STRING;
};

bool DJson::DJsonValue::isInt() const {
    return type == DJson::Type::INT;
};

bool DJson::DJsonValue::isBool() const {
    return type == DJson::Type::BOOL;
};

bool& DJson::DJsonValue::getBool() {
    return boolean;
};

int& DJson::DJsonValue::getInt() {
    return integer;
};

std::string& DJson::DJsonValue::getString() {
    return *string;
};

DJson::DJsonObject& DJson::DJsonValue::getObject() {
    return *object;
};

DJson::DJsonArray& DJson::DJsonValue::getArray() {
    return *array;
};

const bool& DJson::DJsonValue::getBool() const {
    return boolean;
};

const int& DJson::DJsonValue::getInt() const {
    return integer;
};

const std::string& DJson::DJsonValue::getString() const {
    return *string;
};

const DJson::DJsonObject& DJson::DJsonValue::getObject() const {
    return *object;
};

const DJson::DJsonArray& DJson::DJsonValue::getArray() const {
    return *array;
};

const DJson::DJsonObject::KeyValues& DJson::DJsonObject::getKeyValues() const {
    return keyValues;
};

void DJson::DJsonValue::setValue(bool newBoolean) {
    clear();
    boolean = newBoolean;
    type = BOOL;
};

void DJson::DJsonValue::setValue(int newInteger) {
    clear();
    integer = newInteger;
    type = INT;
};

void DJson::DJsonValue::setValue(const char* newString) {
    clear();
    string = new std::string(newString);
    type = STRING;
};

void DJson::DJsonValue::setValue(const std::string& newString) {
    clear();
    string = new std::string(newString);
    type = STRING;
};

void DJson::DJsonValue::setValue(DJsonObject* newObject) {
    clear();
    object = newObject;
    type = OBJECT;
};

void DJson::DJsonValue::setValue(DJsonArray* newArray) {
    clear();
    array = newArray;
    type = ARRAY;
};

void DJson::DJsonObject::addKeyValue(
    DJson::DJsonObject::Key key,
    DJson::DJsonValue value
) {
    keyValues.erase(key);
    keyValues.emplace(std::move(key), std::move(value));
};

const DJson::DJsonArray::Values& DJson::DJsonArray::getValues() const {
    return values;
};

void DJson::DJsonArray::pushBackValue(DJson::DJsonValue value) {
    values.push_back(std::move(value));
};

void DJson::skipWhitespace(const std::string& str, int& index) {
    while (index < static_cast<int>(str.size()) &&
           (str[index] == ' '  ||
            str[index] == '\t' ||
            str[index] == '\n' ||
            str[index] == '\r')) {
        ++index;
    };
};

std::string DJson::parseString(const std::string& jsonString, int& index) {
    std::string result;
    ++index; // skip opening '"'
    while (index < static_cast<int>(jsonString.size())) {
        const char c = jsonString[index];
        if (c == '"') {
            ++index;
            return result;
        };
        if (c == '\\') {
            ++index;
            if (index >= static_cast<int>(jsonString.size())) {
                throw std::runtime_error("Unterminated JSON string");
            };
            switch (jsonString[index]) {
                case '"':  result += '"';  break;
                case '\\': result += '\\'; break;
                case '/':  result += '/';  break;
                case 'b':  result += '\b'; break;
                case 'f':  result += '\f'; break;
                case 'n':  result += '\n'; break;
                case 'r':  result += '\r'; break;
                case 't':  result += '\t'; break;
                default:
                    throw std::runtime_error("Invalid JSON escape sequence");
            }
            ++index;
        } else {
            result += c;
            ++index;
        };
    };
    throw std::runtime_error("Unterminated JSON string");
};

std::string DJson::parseStringKey(
    const std::string& str,
    int& index
) {
    return parseString(str, index);
};

DJson::DJsonValue DJson::parseStringValue(
    const std::string& str,
    int& index
) {
    auto string = parseString(str, index);
    return DJsonValue(new std::string(string));
};

DJson::DJsonValue DJson::parseIntegerValue(
    const std::string& jsonInteger,
    int& index
) {
    const int start = index;
    if (jsonInteger[index] == '-') ++index;
    const int digitStart = index;
    while (index < static_cast<int>(jsonInteger.size()) &&
           jsonInteger[index] >= '0' &&
           jsonInteger[index] <= '9') {
        ++index;
    };
    if (digitStart == index) {
        throw std::runtime_error("Invalid JSON integer");
    };
    return DJsonValue(std::stoi(jsonInteger.substr(start, index - start)));
};

DJson::DJsonValue DJson::parseBoolValue(
    const std::string& jsonBool,
    int& index
) {

    static const char* trueCString    = "true";
    static const int trueCStringSize  = std::strlen(trueCString);

    static const char* falseCString   = "false";
    static const int falseCStringSize = std::strlen(falseCString);

    if (jsonBool.compare(index, trueCStringSize, trueCString) == 0) {
        index += trueCStringSize;
        return DJsonValue(true);
    } else if (jsonBool.compare(index, falseCStringSize, falseCString) == 0) {
        index += falseCStringSize;
        return DJsonValue(false);
    };
    throw std::runtime_error("Error: failed to parse bool");
};

DJson::DJsonValue DJson::parseObject(
    const std::string& jsonObject,
    int& index
) {

    DJson::DJsonValue object(new DJson::DJsonObject());
    ++index; // skip '{'
    skipWhitespace(jsonObject, index);

    if (index < static_cast<int>(jsonObject.size()) &&
        jsonObject[index] == '}') {
        ++index;
        return object;
    };

    while (index < static_cast<int>(jsonObject.size())) {
        skipWhitespace(jsonObject, index);
        if (index >= static_cast<int>(jsonObject.size()) ||
            jsonObject[index] != '"') {
            throw std::runtime_error("Expected object key");
        };
        std::string key = parseStringKey(jsonObject, index);

        skipWhitespace(jsonObject, index);
        if (index >= static_cast<int>(jsonObject.size()) ||
            jsonObject[index] != ':') {
            throw std::runtime_error("Expected ':' after object key");
        }
        ++index; // skip ':'
        DJsonValue value = parseValue(jsonObject, index);
        object.getObject().addKeyValue(std::move(key), std::move(value));

        skipWhitespace(jsonObject, index);
        if (index >= static_cast<int>(jsonObject.size())) {
            throw std::runtime_error("Unterminated JSON object");
        };
        if (jsonObject[index] == ',') { ++index; continue; };
        if (jsonObject[index] == '}') { ++index; return object; };
        throw std::runtime_error("Expected ',' or '}' in object");
    };
    throw std::runtime_error("Unterminated JSON object");
};

DJson::DJsonValue DJson::parseArray(
    const std::string& jsonArray,
    int& index
) {

    DJson::DJsonValue array(new DJson::DJsonArray());

    ++index; // skip '['
    skipWhitespace(jsonArray, index);

    if (index < static_cast<int>(jsonArray.size()) &&
        jsonArray[index] == ']') {
        ++index;
        return array;
    };

    while (index < static_cast<int>(jsonArray.size())) {
        array.getArray().pushBackValue(parseValue(jsonArray, index));
        skipWhitespace(jsonArray, index);
        if (index >= static_cast<int>(jsonArray.size())) {
            throw std::runtime_error("Unterminated JSON array");
        };
        if (jsonArray[index] == ',') { ++index; continue; };
        if (jsonArray[index] == ']') { ++index; return array; };
        throw std::runtime_error("Expected ',' or ']' in array");
    };
    throw std::runtime_error("Unterminated JSON array");
};

DJson::DJsonValue DJson::parseValue(
    const std::string& json,
    int& index
) {
    skipWhitespace(json, index);
    if (index >= static_cast<int>(json.size())) {
        throw std::runtime_error("Unexpected end of JSON");
    };
    const char c = json[index];
    if (c == '{') { return parseObject(json, index); };
    if (c == '[') { return parseArray(json, index); };
    if (c == '"') { return parseStringValue(json, index); };
    if (c == 't' || c == 'f') { return parseBoolValue(json, index); };
    if (c == '-' || (c >= '0' && c <= '9')) { return parseIntegerValue(json, index); };
    throw std::runtime_error("Unexpected JSON character");
};

DJson::DJsonValue DJson::initParse(
    const std::string& json
) {
    int index = 0;
    DJsonValue result = parseValue(json, index);
    skipWhitespace(json, index);
    if (index != static_cast<int>(json.size())) {
        throw std::runtime_error("Unexpected characters after JSON value");
    };
    return result;
};

