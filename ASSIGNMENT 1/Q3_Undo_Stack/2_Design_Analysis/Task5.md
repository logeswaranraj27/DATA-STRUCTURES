# Task 5

A header (.h) declares what exists; a source file (.c) defines how it works. Include guards stop a header from being processed twice. "typedef struct Stack Stack;" gives only the name, so main.c can hold a pointer but cannot read the fields.  
```
stack.h
 main.c uses
 stack.c implements
```
