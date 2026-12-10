
#pragma once

#include "languages/Language.h"

extern "C" const TSLanguage* tree_sitter_cpp();

extern Language::TreeSitterLanguage DEFAULT_CPP_TS_LANGUAGE;

extern const char* DEFAULT_CPP_LANGUAGE_CONFIG_JSON;
