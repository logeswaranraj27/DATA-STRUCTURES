# Task 6

Factorial: T(n) = T(n-1) + c = T(n-k) + kc. With k = n - 1: T(n) = O(n).  
Hanoi: T(n) = 2T(n-1) + 1 = 4T(n-2) + 3 = ... With T(1) = 1: T(n) = 2^n - 1 = O(2^n).  
Binary search: T(n) = T(n/2) + c = T(n/2^k) + kc. With k = log n: T(n) = O(log n).  
