
REM clears CMake build cache
REM useful to do clean builds and runs

pushd "%~dp0..\.."

rmdir /s /q build

popd
