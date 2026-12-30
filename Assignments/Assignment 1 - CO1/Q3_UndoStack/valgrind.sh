#!/bin/sh
# Run inside WSL / Linux:  bash valgrind.sh
echo "=== 1. With st_destroy (no leak expected) ==="
gcc -std=c99 -Wall -Wextra -g stack.c main.c -o main_vg
valgrind --leak-check=full ./main_vg > out_array.txt
echo
echo "=== 2. st_destroy removed (leak expected) ==="
gcc -std=c99 -Wall -Wextra -g -DNO_DESTROY stack.c main.c -o main_leak
valgrind --leak-check=full ./main_leak > /dev/null
echo
echo "=== 3. Array and linked list output compared with diff ==="
gcc -std=c99 -Wall -Wextra stack_linked.c main.c -o main_ll
./main_ll > out_linked.txt
if diff out_array.txt out_linked.txt; then echo "diff: no differences"; fi
rm -f main_vg main_leak main_ll
