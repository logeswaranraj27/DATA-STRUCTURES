#!/bin/sh
cp ../1_Implementation/edits.txt .
echo "== with st_destroy (no leak report) =="
gcc -std=c99 -Wall -Wextra -g -fsanitize=address -I../1_Implementation ../1_Implementation/main.c ../1_Implementation/stack.c -o ok && ./ok
echo "== st_destroy removed (leak report) =="
gcc -std=c99 -Wall -Wextra -g -fsanitize=address -DLEAK -I../1_Implementation ../1_Implementation/main.c ../1_Implementation/stack.c -o bad && ./bad
