# Question 3: ADT in C (text editor undo stack)

## Compile and run

On Windows, double-click `run.bat`, or type in this folder:

```
gcc -std=c99 -Wall -Wextra -c stack.c
gcc -std=c99 -Wall -Wextra -c main.c
gcc -std=c99 -Wall -Wextra stack.o main.o -o main.exe
gcc -std=c99 -Wall -Wextra stack_linked.c main.c -o main_linked.exe
gcc -std=c99 -Wall -Wextra leakcheck.c -o leakcheck.exe
gcc -std=c99 -Wall -Wextra stack.c growth.c -o growth.exe
gcc -std=c99 -Wall -Wextra -DGROW_BY_10 stack.c growth.c -o growth10.exe
gcc -std=c99 -Wall -Wextra menu.c -o menu.exe
menu.exe
```

On Ubuntu/WSL: `bash build.sh` or `make`, and `bash valgrind.sh` for the memory checks. See WSL_steps.txt.

The program shows a menu. Enter a task number from 1 to 12, or 0 to exit.

## Files

- `Makefile`: build or run script
- `WSL_steps.txt`: notes
- `bad.c`: deliberately does not compile (shows encapsulation)
- `build.sh`: build or run script
- `edits.txt`: input file
- `growth.c`: C source
- `leakcheck.c`: C source
- `main.c`: C source
- `menu.c`: C source
- `run.bat`: build or run script
- `stack.c`: C source
- `stack.h`: header file
- `stack_linked.c`: C source
- `stack_stats.h`: header file
- `valgrind.sh`: build or run script

## Sample output

![Sample output](screenshots/task01.png)

All screenshots are in the [screenshots](screenshots) folder.
