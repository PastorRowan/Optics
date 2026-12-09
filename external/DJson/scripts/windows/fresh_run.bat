
REM Runs a clean build by following these steps:
REM 1. Clears CMake build cache
REM 2. generates build
REM 3. executes build
REM 4. runs application

call "%~dp0clear_build_cache.bat"
call "%~dp0generate_build.bat"
call "%~dp0execute_build.bat"
call "%~dp0run.bat"
