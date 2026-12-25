@echo off
setlocal
cd /d "%~dp0"
cmake -S .. -B build -G Ninja "-DCMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1510_64/bin/g++.exe"
if errorlevel 1 exit /b 1
cmake --build build
endlocal
