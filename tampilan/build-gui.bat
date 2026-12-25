@echo off
setlocal
cd /d "%~dp0"
cmake -S .. -B build -G Ninja
if errorlevel 1 exit /b 1
cmake --build build
endlocal
