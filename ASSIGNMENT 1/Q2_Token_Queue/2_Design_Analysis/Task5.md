# Task 5

| Axiom | How the code satisfies it |
|---|---|
| IsEmpty(Create()) = true | create sets size = 0 |
| IsEmpty(Enqueue(q, x)) = false | enqueue increases size |
| Front(Enqueue(Create(), x)) = x | first item is stored at the front |
| Dequeue(Enqueue(Create(), x)) gives an empty queue | size goes 1 then 0 |
