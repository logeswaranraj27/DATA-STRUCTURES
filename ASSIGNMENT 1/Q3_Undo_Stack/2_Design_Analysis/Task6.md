# Task 6

st_create allocates the struct and the data array. st_push uses realloc when full. st_destroy frees data first, then the struct.  
| State | Struct Stack | data array (heap) |
|---|---|---|
| Before growth | top = 3, capacity = 4 | [a][b][c][d] |
| After pushing e | top = 4, capacity = 8 | [a][b][c][d][e][ ][ ][ ] |
| Block | Allocated by | Freed by |
| Struct Stack | st_create (malloc) | st_destroy |
| data array | st_create (malloc), st_push (realloc) | st_destroy (old block: realloc) |
