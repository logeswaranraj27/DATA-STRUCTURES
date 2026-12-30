# Task 5

| Fragment | T(n) by frequency count | Order |
|---|---|---|
| (a) single loop | n increments, n + 1 tests | O(n) |
| (b) nested loops | n x n increments | O(n^2) |
| (c) i *= 2 | ceil(log2 n) increments | O(log n) |
| (d) inner loop to i | 0 + 1 + ... + (n-1) = n(n-1)/2 | O(n^2) |
