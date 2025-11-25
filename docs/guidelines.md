# Starwright 4x Programming Guidelines

## Pass by Reference vs. Value
In general, prefer to pass by value unless there is a performance or logic reason to pass by reference. Some valid reasons to pass by reference are:
- To avoid unnecessary copy constructor calls, particularly when deep copies could be performed
- The data is a POD type greater than 64 bytes
- The original value should be editable on the other side of the function call

## Pointers and References
Pointers and references should never be used as persistent references to data unless strictly necessary. Smart pointers should not be used.