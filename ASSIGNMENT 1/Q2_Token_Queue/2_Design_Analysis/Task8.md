# Task 8

Only the file linked (and the USE_LIST flag) changed. The driver logic and function calls stayed the same. The driver depends on what a queue does, not how it is stored: this is abstraction. Keeping storage details in the implementation file is information hiding. Here the struct is visible in queue.h, so hiding is by convention.  
