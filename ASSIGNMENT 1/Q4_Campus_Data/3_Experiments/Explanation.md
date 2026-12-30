Task 9: unsigned types wrap around to 0. 0.1 + 0.2 is not exactly 0.3 in binary, so the double test is false; float rounding makes its test true.

Task 11: array elements are next to each other, so the cache works well. List nodes need a pointer jump each and use more memory.
