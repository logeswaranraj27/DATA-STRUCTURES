# Task 8

| Method | Effect | Use |
|---|---|---|
| Return code | Caller decides what to do | Expected errors |
| assert() | Stops the program; can be switched off | Programmer bugs |
| exit() | Kills the whole program | Unrecoverable errors |

st_pop uses a return code: popping an empty stack is normal when undoing, and the editor must not close.  
