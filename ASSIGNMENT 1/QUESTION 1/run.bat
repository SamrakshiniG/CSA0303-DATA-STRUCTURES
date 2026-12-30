@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra -c stack.c
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra -c main.c
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra stack.o main.o -o main.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra stack_linked.c main.c -o main_linked.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra leakcheck.c -o leakcheck.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra stack.c growth.c -o growth.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra -DGROW_BY_10 stack.c growth.c -o growth10.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra menu.c -o menu.exe
if errorlevel 1 goto fail
menu.exe
pause
exit /b 0
:fail
echo Compilation failed. Send a screenshot of this window.
pause
