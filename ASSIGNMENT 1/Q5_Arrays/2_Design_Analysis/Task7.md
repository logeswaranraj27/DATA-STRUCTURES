# Task 7

| Operation | Best | Average | Worst |
|---|---|---|---|
| Insert | 0 (at end) | n/2 | n (at front) |
| Delete | 0 (last) | (n - 1)/2 | n - 1 (first) |

Average insert: positions 0..n are equally likely, shifts are n - p, so the mean is n/2. Average delete: shifts are n - 1 - p for p = 0..n-1, so the mean is (n - 1)/2.  
