
#include "languages/CppLanguage.h"

extern "C" {
    const TSLanguage* tree_sitter_cpp();
};

const TSLanguage* languages::DEFAULT_CPP_TS_LANGUAGE = tree_sitter_cpp();

const std::string languages::DEFAULT_CPP_TAGS_QUERY = R"tagsQuery(

(struct_specifier name: (type_identifier) @name body:(_)) @definition.class

(declaration type: (union_specifier name: (type_identifier) @name)) @definition.class

(function_declarator declarator: (identifier) @name) @definition.function

(function_declarator declarator: (field_identifier) @name) @definition.function

(function_declarator declarator: (qualified_identifier scope: (namespace_identifier) @local.scope name: (identifier) @name)) @definition.method

(type_definition declarator: (type_identifier) @name) @definition.type

(enum_specifier name: (type_identifier) @name) @definition.type

(class_specifier name: (type_identifier) @name) @definition.class

)tagsQuery";

const std::string languages::DEFAULT_CPP_HIGHLIGHT_QUERY = R"highlightQuery(

; ─── Control flow keywords ─────────────────────────────
;
[
  \"if\"
  \"else\"
  \"for\"
  \"while\"
  \"do\"
  \"switch\"
  \"case\"
  \"default\"
  \"break\"
  \"continue\"
  \"return\"
  \"goto\"
  \"try\"
  \"catch\"
  \"throw\"
  \"co_await\"
  \"co_return\"
  \"co_yield\"
] @keyword.control

; ─── General keywords ──────────────────────────────────
;
[
  \"class\"
  \"struct\"
  \"union\"
  \"enum\"
  \"namespace\"
  \"template\"
  \"typename\"
  \"public\"
  \"private\"
  \"protected\"
  \"virtual\"
  \"static\"
  \"const\"
  \"constexpr\"
  \"consteval\"
  \"constinit\"
  \"inline\"
  \"friend\"
  \"extern\"
  \"mutable\"
  \"typedef\"
  \"alignof\"
  \"noexcept\"
  \"static_assert\"
  \"decltype\"
  \"concept\"
  \"alignas\"
  \"using\"
  \"delete\"
  \"new\"
  \"requires\"
] @keyword

(auto) @keyword

; ─── Constants ─────────────────────────────────────────
;
(true) @constant.builtin
(false) @constant.builtin
\"nullptr\" @constant.builtin


; ─── Types ─────────────────────────────────────────────

(primitive_type) @type.builtin
(type_descriptor) @type.builtin
(type_identifier) @type


; ─── Namespaces ────────────────────────────────────────
; { \"namespace_identifier\", GREEN },
(namespace_identifier) @namespace


; ─── Functions ─────────────────────────────────────────
;

(function_declarator
  declarator: (identifier) @function)

(function_definition
    declarator: (function_declarator
        parameters: (parameter_list
            (parameter_declaration
                declarator: (identifier) @parameter)))
    body: (compound_statement
        (identifier) @parameter.usage))

; ─── Parameters ────────────────────────────────────────
; gets orange

(parameter_declaration
  declarator: (identifier) @parameter)


; idk what colour yet just give default for now
; ─── Literals ──────────────────────────────────────────

(string_literal) @string
(raw_string_literal) @string
(char_literal) @character
(number_literal) @number


; ─── Comments ──────────────────────────────────────────

(comment) @comment


; ─── Preprocessor directives ───────────────────────────

(preproc_include) @preprocessor
(preproc_def) @preprocessor
(preproc_function_def) @preprocessor
(preproc_call) @preprocessor
(preproc_if) @preprocessor
(preproc_ifdef) @preprocessor
(preproc_elif) @preprocessor
(preproc_else) @preprocessor
(preproc_directive) @preprocessor

(preproc_include path: (system_lib_string) @include.path)

; ─── Macros ────────────────────────────────────────────


; ─── Properties / fields ───────────────────────────────

(field_identifier) @property


; ─── Other identifiers ─────────────────────────────────

(this) @variable.builtin
\"operator\" @operator

)highlightQuery";

const std::unordered_map<std::string, char> languages::DEFAULT_CPP_LANGUAGE_CAPTURE_STYLES = {
    {"keyword.control", 'B'},
    {"keyword", 'B'},
    {"constant.builtin", 'B'},
    {"type.builtin", 'B'},
    {"type", 'D'},
    {"namespace", 'D'},
    {"function", 'E'},
    {"parameter", 'F'},
    {"string", 'C'},
    {"character", 'C'},
    {"number", 'C'},
    {"comment", 'D'},
    {"preprocessor", 'B'},
    {"macro", 'E'},
    {"property", 'C'},
    {"variable.builtin", 'C'},
    {"operator", 'A'},
    {"include.path", 'C'}
};

const std::unordered_map<char, Fl_Color> languages::DEFAULT_CPP_STYLES = {
    {'A', fl_rgb_color(212, 212, 212)},
    {'B', fl_rgb_color(86, 156, 214)},
    {'C', fl_rgb_color(165, 214, 255)},
    {'D', fl_rgb_color(78, 201, 176)},
    {'E', fl_rgb_color(210, 168, 255)},
    {'F', fl_rgb_color(255, 166, 87)}
};

const languages::LanguageConfig languages::DEFAULT_CPP_LANGUAGE_CONFIG(
    tree_sitter_cpp(),
    DEFAULT_CPP_HIGHLIGHT_QUERY,
    DEFAULT_CPP_TAGS_QUERY,
    DEFAULT_CPP_LANGUAGE_CAPTURE_STYLES,
    DEFAULT_CPP_STYLES
);

/*
const char* DEFAULT_CPP_LANGUAGE_CONFIG_JSON =  R"json(
{
    "highlightQuery": "

${DEFAULT_CPP_HIGHLIGHT_QUERY}

    ",

    "captureStyles": "
        ${DEFAULT_CPP_LANGUAGE_CAPTURE_STYLES}
    "

    "tagsQuery": "

        ${DEFAULT_CPP_TAGS_QUERY}

    ",

    "styles": ${DEFAULT_CPP_STYLES}
}

)json";
*/
