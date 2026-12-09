
@echo off

set "PROJECT_DIR=%~dp0..\.."

cmake -DHEADER="%PROJECT_DIR%\DJson.h" ^
      -DSOURCE="%PROJECT_DIR%\DJson.cpp" ^
      -DOUTPUT="%PROJECT_DIR%\dist\DJson.h" ^
      -P "%PROJECT_DIR%\Amalgamate.cmake"

if errorlevel 1 exit /b 1

echo.
echo DJson amalgamation completed.
