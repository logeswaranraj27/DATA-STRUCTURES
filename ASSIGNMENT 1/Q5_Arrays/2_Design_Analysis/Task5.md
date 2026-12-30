# Task 5

1-D with lower bound L: Loc(A[i]) = Base + w(i - L).  
2-D with bounds L1..U1 and L2..U2, rows m = U1 - L1 + 1, columns n = U2 - L2 + 1.  
Row-major: skip (i - L1) full rows, then (j - L2) elements: Base + w((i - L1)n + (j - L2)).  
Column-major: skip (j - L2) full columns, then (i - L1): Base + w((j - L2)m + (i - L1)).  
The two differ whenever (i - L1)n + (j - L2) is not equal to (j - L2)m + (i - L1), for example any inner cell of a non-square array.  
