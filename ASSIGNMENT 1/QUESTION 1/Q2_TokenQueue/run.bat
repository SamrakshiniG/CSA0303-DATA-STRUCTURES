@echo off
cd /d "%~dp0"
gcc --version
gcc -std=c99 -Wall -Wextra driver.c queue_impl.c -o driver_array.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra -DUSE_LINKED driver.c queue_impl.c -o driver_linked.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra tests.c queue_impl.c -o tests_array.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra -DUSE_LINKED tests.c queue_impl.c -o tests_linked.exe
if errorlevel 1 goto fail
gcc -std=c99 -Wall -Wextra menu.c -o menu.exe
if errorlevel 1 goto fail
menu.exe
pause
exit /b 0
:fail
echo Compilation failed. Send a screenshot of this window.
pause
