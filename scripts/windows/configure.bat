
REM Configures build
REM Uses ninja as the build executor

pushd "%~dp0..\.."

cmake --preset clang64

popd
