#!/bin/sh
for opt in -O0 -O2; do
  gcc -std=c99 -Wall -Wextra $opt Task11.c -o t
  for tail in 0 1; do
    for n in 10000 100000 500000 1000000; do
      echo "$opt tail=$tail n=$n"
      ./t $n $tail || echo "CRASHED"
    done
  done
done
