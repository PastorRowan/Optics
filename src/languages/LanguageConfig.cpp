
#include "languages/LanguageConfig.h"
#include "helpers.h"

#include <DJson.h>

const TSLanguage* languages::LanguageConfig::DEFAULT_TS_LANGUAGE = nullptr;
const std::string languages::LanguageConfig::DEFAULT_HIGHLIGHT_QUERY = "";
const std::string languages::LanguageConfig::DEFAULT_TAGS_QUERY = "";

languages::LanguageConfig::LanguageConfig(
    const TSLanguage* treeSitterLanguage,
    std::string highlightQuery,
    std::string tagsQuery,
    std::unordered_map<std::string, char> captureStyles,
    std::unordered_map<char, Fl_Color> styles
):
    tsLanguage(treeSitterLanguage),
    highlightQuery(std::move(highlightQuery)),
    tagsQuery(std::move(tagsQuery)),
    captureStyles(std::move(captureStyles)) {

    styleTable.reserve(styles.size());

    for (const auto& styleKeyValue : styles) {
        const auto& styleKey = styleKeyValue.first;
        const auto& styleColor = styleKeyValue.second;
        Fl_Text_Display::Style_Table_Entry style = {
            .color = styleColor,
            .font = FL_COURIER,
            .size = 14
        };
        styleTable.push_back(style);
    };

};

void languages::LanguageConfig::loadJson(
    const std::string& json
) {

    const auto& jsonValue = DJson::initParse(json);

    if (jsonValue.isObject()) {
        const auto& kvs = jsonValue.getObject().getKeyValues();
        // tagsQuery
        const auto tagsQueryKvCit = kvs.find("tagsQuery");
        if (tagsQueryKvCit != kvs.cend()) {
            const auto& value = tagsQueryKvCit->second;
            if (value.isString()) {
                tagsQuery = value.getString();
            };
        };
        // highlightQuery
        const auto queryKvCit = kvs.find("highlightQuery");
        if (queryKvCit != kvs.cend()) {
            const auto& value = queryKvCit->second;
            if (value.isString()) {
                highlightQuery = value.getString();
            };
        };
        // styles
        const auto stylesKvCit = kvs.find("styles");
        if (stylesKvCit != kvs.cend()) {
            const auto& stylesValue = stylesKvCit->second;
            if (stylesValue.isObject()) {
                const auto& stylesKvs = stylesValue.getObject().getKeyValues();
                // Determine the required style table size.
                std::size_t styleCount = 0;
                for (const auto& styleKv : stylesKvs) {
                    const auto& key = styleKv.first;
                    if (key.size() != 1) {
                        continue;
                    };
                    const char styleId = key[0];
                    if (styleId < 'A' || styleId > 'Z') {
                        continue;
                    };
                    styleCount = std::max(
                        styleCount,
                        static_cast<std::size_t>(styleId - 'A' + 1)
                    );
                };
                // Initialise all styles with default formatting.
                styleTable.resize(
                    styleCount,
                    helpers::createStyle()
                );
                // Populate the style table.
                for (const auto& styleKv : stylesKvs) {
                    const auto& key = styleKv.first;
                    const auto& value = styleKv.second;
                    if (
                        key.size() != 1 ||
                        !value.isObject()
                    ) {
                        continue;
                    };
                    const char styleId = key[0];
                    if (styleId < 'A' || styleId > 'Z') {
                        continue;
                    };
                    const std::size_t index = static_cast<std::size_t>(styleId - 'A');
                    const auto& properties = value.getObject().getKeyValues();
                    auto style = helpers::createStyle();
                    // Read text colour.
                    const auto colorCit = properties.find("color");
                    if (colorCit != properties.cend()) {
                        const auto& colorValue = colorCit->second;
                        if (colorValue.isString()) {
                            style.color = helpers::parseFlColor(
                                colorValue.getString().c_str()
                            );
                        };
                    };
                    styleTable[index] = style;
                };
            };
        };
        // ─── Capture styles ─────────────────────────────
        const auto captureStylesCit = kvs.find("captureStyles");
        if (captureStylesCit != kvs.cend()) {
            const auto& value = captureStylesCit->second;
            if (value.isObject()) {
                const auto& captureKvs = value.getObject().getKeyValues();
                for (const auto& captureKv : captureKvs) {
                    const auto& key = captureKv.first;
                    const auto& captureValue = captureKv.second;
                    if (
                        captureValue.isString() &&
                        captureValue.getString().size() == 1
                    ) {
                        captureStyles[key] = captureValue.getString()[0];
                    };
                };
            };
        };
    };

};
