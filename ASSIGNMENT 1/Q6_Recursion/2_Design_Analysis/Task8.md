# Task 8

| Aspect | Recursion | Iteration |
|---|---|---|
| Time | Extra call overhead | Faster |
| Space | Grows with depth | Usually O(1) |
| Clarity | Natural for trees, Hanoi | Natural for counting |
| Risk | Stack overflow | Endless loop |

Tail-call optimisation reuses the current frame when the recursive call is the last action. The C standard does not require it, so a compiler may or may not do it (gcc usually does at -O2, not at -O0).  
