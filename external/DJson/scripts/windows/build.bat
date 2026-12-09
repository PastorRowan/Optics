
REM Builds application using build configuration

pushd "%~dp0..\.."

cmake --build --preset clang64

popd
