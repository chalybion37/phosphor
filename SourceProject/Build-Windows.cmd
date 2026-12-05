@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 goto missing
where g++ >nul 2>nul
if errorlevel 1 goto missing
if not exist deps mkdir deps
if not exist deps\JUCE-7.0.12\modules tar -xf vendor\JUCE-7.0.12.tar.gz -C deps
if errorlevel 1 goto failed
if not exist deps\SDL2-2.32.10\x86_64-w64-mingw32 tar -xf vendor\SDL2-devel-2.32.10-mingw.tar.gz -C deps
if errorlevel 1 goto failed
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto failed
cmake --build build --parallel 3
if errorlevel 1 goto failed
echo Finished. See build\PhosphorSuite.vst3 and build\Phosphor.exe.
pause
exit /b 0
:missing
echo Install CMake, GNU Make and a 64-bit MinGW-w64 POSIX C++ compiler first.
:failed
echo Build failed. Use a MinGW developer environment, not Visual Studio/MSVC.
pause
exit /b 1
