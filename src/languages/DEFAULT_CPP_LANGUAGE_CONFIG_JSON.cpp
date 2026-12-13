
#include "languages/CppLanguage.h"

const char* DEFAULT_CPP_LANGUAGE_CONFIG_JSON =  R"json(
{
    "highlightQuery": "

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

    ",

    "captureStyles": {
        "keyword.control": "B",
        "keyword": "B",
        "constant.builtin": "B",
        "type.builtin": "B",
        "type": "D",
        "namespace": "D",
        "function": "E",
        "parameter": "F",
        "parameter": "F",
        "string": "C",
        "character": "C",
        "number": "C",
        "comment": "D",
        "preprocessor": "B",
        "macro": "E",
        "property": "C",
        "variable.builtin": "C",
        "operator": "A",
        "include.path": "C"
    },

    "tagsQuery": "

(struct_specifier name: (type_identifier) @name body:(_)) @definition.class

(declaration type: (union_specifier name: (type_identifier) @name)) @definition.class

(function_declarator declarator: (identifier) @name) @definition.function

(function_declarator declarator: (field_identifier) @name) @definition.function

(function_declarator declarator: (qualified_identifier scope: (namespace_identifier) @local.scope name: (identifier) @name)) @definition.method

(type_definition declarator: (type_identifier) @name) @definition.type

(enum_specifier name: (type_identifier) @name) @definition.type

(class_specifier name: (type_identifier) @name) @definition.class

    ",

    "styles": {
        "A": {
            "color": "#D4D4D4"
        },
        "B": {
            "color": "#569CD6"
        },
        "C": {
            "color": "#A5D6FF"
        },
        "D": {
            "color": "#4EC9B0"
        },
        "E": {
            "color": "#D2A8FF"
        },
        "F": {
            "color": "#FFA657"
        }
    }
}

)json";
