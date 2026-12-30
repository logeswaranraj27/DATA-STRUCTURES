# Task 7

Doubling: copies happen at sizes 4, 8, 16, ... up to below n. Their sum is less than 2n. So n pushes cost n writes + less than 2n copies = O(n), which is O(1) amortised per push.  
Fixed +10: a copy happens every 10 pushes, of sizes about 10, 20, 30, ... n. Sum = 10(1 + 2 + ... + n/10), about n x n / 20 = O(n x n).  
