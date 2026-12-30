# Question 7: Performance analysis of search and sort

## Compile and run

On Windows, double-click `run.bat`, or type in this folder:

```
gcc -std=c99 -Wall -Wextra q7.c -o q7.exe -lm
q7.exe
```

Run Task 9 before Tasks 10 and 12. To plot with gnuplot: `gnuplot plot.gp`.

The program shows a menu. Enter a task number from 1 to 12, or 0 to exit.

## Files

- `data_random_10000.txt`: generated input data set
- `data_random_50000.txt`: generated input data set
- `data_reversed_10000.txt`: generated input data set
- `data_reversed_50000.txt`: generated input data set
- `data_sorted_10000.txt`: generated input data set
- `data_sorted_50000.txt`: generated input data set
- `plot.gp`: gnuplot script for the graph
- `q7.c`: C source
- `run.bat`: build or run script
- `timings.dat`: measured timings used by plot.gp

## Sample output

![Sample output](screenshots/task01.png)

All screenshots are in the [screenshots](screenshots) folder.
