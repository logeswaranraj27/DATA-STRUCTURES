#!/bin/sh
gcc -std=c99 -Wall -Wextra ../1_Implementation/driver.c ../1_Implementation/queue_array.c -o a
gcc -std=c99 -Wall -Wextra -DUSE_LIST ../1_Implementation/driver.c ../1_Implementation/queue_list.c -o l
cp ../1_Implementation/ops.txt .
./a > array.txt; ./l > list.txt
echo "ARRAY                                   | LINKED LIST"
paste -d'|' array.txt list.txt
