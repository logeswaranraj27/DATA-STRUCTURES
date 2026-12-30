# Task 6

O(g): f(n) <= c g(n) for all n >= n0 (upper bound).  
Omega(g): f(n) >= c g(n) for all n >= n0 (lower bound).  
Theta(g): c1 g(n) <= f(n) <= c2 g(n) for all n >= n0 (tight bound).  
Proof for f(n) = 3n^2 + 5n + 2, n >= 1:  
Lower: 3n^2 <= f(n). Upper: f(n) <= 3n^2 + 5n^2 + 2n^2 = 10n^2.  
So c1 = 3, c2 = 10, n0 = 1, and f(n) = Theta(n^2).  
