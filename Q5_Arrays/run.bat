@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra q5.c -o q5.exe
if errorlevel 1 (
  echo Compilation failed. Send a screenshot of this window.
  pause
  exit /b 1
)
q5.exe
pause
