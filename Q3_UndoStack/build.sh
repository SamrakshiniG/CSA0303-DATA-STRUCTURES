#!/bin/sh
# compile separately, then link
set -e
gcc -std=c99 -Wall -Wextra -c stack.c
gcc -std=c99 -Wall -Wextra -c main.c
gcc stack.o main.o -o main
echo "Built ./main"
