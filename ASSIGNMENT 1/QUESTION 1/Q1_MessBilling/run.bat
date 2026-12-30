@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra q1.c -o q1.exe
if errorlevel 1 (
  echo Compilation failed. Send a screenshot of this window.
  pause
  exit /b 1
)
q1.exe
pause
