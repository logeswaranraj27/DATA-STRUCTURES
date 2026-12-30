# Task 5

Call stack for fact(4). Build-up goes down, unwinding goes up.  
| Frame | Call | Returns |
|---|---|---|
| 1 | fact(4) | 4 x 6 = 24 |
| 2 | fact(3) | 3 x 2 = 6 |
| 3 | fact(2) | 2 x 1 = 2 |
| 4 | fact(1), base case | 1 |

Recursion tree for fib(5). fib(1) and fib(0) are base cases, the others are recursive. Total calls = 15.  
```
fib(5)
 fib(4)
  fib(3)
   fib(2)
    fib(1)
    fib(0)
   fib(1)
  fib(2)
   fib(1)
   fib(0)
 fib(3)
  fib(2)
   fib(1)
   fib(0)
  fib(1)
```
