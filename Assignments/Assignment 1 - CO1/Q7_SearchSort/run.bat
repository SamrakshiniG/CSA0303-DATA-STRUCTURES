@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra q7.c -o q7.exe -lm
if errorlevel 1 (
  echo Compilation failed. Send a screenshot of this window.
  pause
  exit /b 1
)
q7.exe
pause
