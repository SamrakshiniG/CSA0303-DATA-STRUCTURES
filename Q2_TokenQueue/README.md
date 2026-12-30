# Question 2: Abstract data types (hospital token queue)

## Compile and run

On Windows, double-click `run.bat`, or type in this folder:

```
gcc -std=c99 -Wall -Wextra driver.c queue_impl.c -o driver_array.exe
gcc -std=c99 -Wall -Wextra -DUSE_LINKED driver.c queue_impl.c -o driver_linked.exe
gcc -std=c99 -Wall -Wextra tests.c queue_impl.c -o tests_array.exe
gcc -std=c99 -Wall -Wextra -DUSE_LINKED tests.c queue_impl.c -o tests_linked.exe
gcc -std=c99 -Wall -Wextra menu.c -o menu.exe
menu.exe
```

The program shows a menu. Enter a task number from 1 to 12, or 0 to exit.

## Files

- `driver.c`: C source
- `menu.c`: C source
- `ops.txt`: input file
- `queue.h`: header file
- `queue_array.c`: C source
- `queue_impl.c`: C source
- `queue_linked.c`: C source
- `queue_spec.txt`: notes
- `run.bat`: build or run script
- `tests.c`: C source

## Sample output

![Sample output](screenshots/task01.png)

All screenshots are in the [screenshots](screenshots) folder.
