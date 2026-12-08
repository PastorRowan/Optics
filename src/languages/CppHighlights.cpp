
const char* CppHighlights = R"SCM(

; ─── Control flow keywords ─────────────────────────────
; All get dark blue
[
  "if"
  "else"
  "for"
  "while"
  "do"
  "switch"
  "case"
  "default"
  "break"
  "continue"
  "return"
  "goto"
  "try"
  "catch"
  "throw"
  "co_await"
  "co_return"
  "co_yield"
] @keyword.control

; ─── General keywords ──────────────────────────────────
; All get dark blue
[
  "class"
  "struct"
  "union"
  "enum"
  "namespace"
  "template"
  "typename"
  "public"
  "private"
  "protected"
  "virtual"
  "static"
  "const"
  "constexpr"
  "consteval"
  "constinit"
  "inline"
  "friend"
  "extern"
  "mutable"
  "auto"
  "typedef"
  "alignof"
  "noexcept"
  "static_assert"
  "decltype"
  "concept"
  "alignas"
  "using"
  "delete"
  "new"
  "requires"
] @keyword


; ─── Constants ─────────────────────────────────────────
; all get dark blue
[
  "true"
  "false"
  "nullptr"
] @constant.builtin


; ─── Types ─────────────────────────────────────────────
; get this
; // Types 
; { "primitive_type",  DARK_BLUE },
; { "type_descriptor", DARK_BLUE },
; { "type_identifier", GREEN },
;

(primitive_type) @type.builtin
(type_descriptor) @type.builtin
(type_identifier) @type


; ─── Namespaces ────────────────────────────────────────
; { "namespace_identifier", GREEN },
(namespace_identifier) @namespace


; ─── Functions ─────────────────────────────────────────
; gets GREY

(function_declarator
  declarator: (identifier) @function)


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
(preproc_endif) @preprocessor
(preproc_directive) @preprocessor


; ─── Macros ────────────────────────────────────────────

(macro_identifier) @macro


; ─── Properties / fields ───────────────────────────────

(field_identifier) @property


; ─── Other identifiers ─────────────────────────────────

(this) @variable.builtin
(operator) @operator

)SCM";
