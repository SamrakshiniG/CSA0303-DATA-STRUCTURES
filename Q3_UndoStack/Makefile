CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

main: stack.o main.o
	$(CC) stack.o main.o -o main

stack.o: stack.c stack.h stack_stats.h
	$(CC) $(CFLAGS) -c stack.c

main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f main *.o
