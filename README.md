
# Optics
Optics

ctags.exe ^
    -R ^
    --langmap=C:.c.h ^
    --langmap=C++:.cpp.hpp ^
    --exclude=.git ^
    --exclude=.vscode ^
    --exclude=build ^
    --exclude=scripts ^
    --exclude=CMakeLists.txt ^
    --exclude=CMakePresets.json ^
    --exclude=LICENSE ^
    --exclude=README.md ^
    .
