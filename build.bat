@echo off
setlocal

:: Set VS environment
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

:: Create build directory
if not exist build mkdir build
cd build

:: Configure with CMake
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_INCLUDE_PATH=C:/Users/cxxyt/Downloads/opencascade-7.9.3-vc14-64/opencascade-7.9.3-vc14-64/inc ^
    -DCMAKE_LIBRARY_PATH=C:/Users/cxxyt/Downloads/opencascade-7.9.3-vc14-64/opencascade-7.9.3-vc14-64/win64/vc14/lib ^
    ..

:: Build
cmake --build . --config Release

echo.
echo Build complete!
pause
