# Task 7

| Aspect | Circular array | Linked list |
|---|---|---|
| Capacity | Fixed N | Memory limit (we cap at N) |
| Memory per element | 4 bytes | 16 bytes on 64-bit |
| Time per operation | O(1) | O(1), slower due to malloc and free |
| Failure | Queue full | malloc returns NULL |
