@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra q6.c -o q6.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra depth.c -o depth.exe
if errorlevel 1 goto fail
q6.exe
pause
exit /b 0
:fail
echo Compilation failed. Send a screenshot of this window.
pause
