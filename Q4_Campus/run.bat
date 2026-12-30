@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra q4.c -o q4.exe
if errorlevel 1 (
  echo Compilation failed. Send a screenshot of this window.
  pause
  exit /b 1
)
q4.exe
pause
