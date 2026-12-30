#!/bin/sh
cp ../1_Implementation/edits.txt .
gcc -std=c99 -Wall -Wextra -I../1_Implementation ../1_Implementation/main.c ../1_Implementation/stack.c -o a && ./a > a.txt
gcc -std=c99 -Wall -Wextra -I../1_Implementation ../1_Implementation/main.c stack_list.c -o l && ./l > l.txt
diff a.txt l.txt && echo "Identical output"
