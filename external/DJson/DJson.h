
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
