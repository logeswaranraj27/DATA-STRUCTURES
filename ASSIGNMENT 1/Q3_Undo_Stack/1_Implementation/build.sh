#!/bin/sh
# Task 4: compile separately, then link
gcc -std=c99 -Wall -Wextra -c stack.c &&
gcc -std=c99 -Wall -Wextra -c main.c &&
gcc stack.o main.o -o editor &&
./editor
