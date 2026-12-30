#!/bin/sh
# runs Tasks 10-12 for both versions
for v in array list; do
  F="-I../1_Implementation"; [ $v = list ] && F="$F -DUSE_LIST"
  echo "===== $v ====="
  for n in 1 2 5; do gcc -std=c99 -Wall -Wextra $F -DN=$n Task10.c ../1_Implementation/queue_$v.c -o t && ./t; done
  gcc -std=c99 -Wall -Wextra $F Task11.c ../1_Implementation/queue_$v.c -o t && ./t
  gcc -std=c99 -Wall -Wextra $F -DN=1000 Task12.c ../1_Implementation/queue_$v.c -o t && ./t
done
