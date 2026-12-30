Task 9: plain Fibonacci calls grow exponentially, memo grows linearly (2n - 1) and the loop takes n steps.

Task 11: each call uses a stack frame, so deep recursion overflows the stack. At -O2 gcc usually turns the tail call into a loop.
