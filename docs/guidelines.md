# Starwright 4x Programming Guidelines

## Pass by Reference vs. Value
In general, prefer to pass by value unless there is a performance or logic reason to pass by reference. Some valid reasons to pass by reference are:
- To avoid unnecessary copy constructor calls, particularly when deep copies could be performed
- The data is a POD type greater than 64 bytes
- The original value should be editable on the other side of the function call

## Pointers and References
Pointers and references should never be used as persistent references to data unless strictly necessary. Smart pointers should not be used.

## Class/Struct Members - Public vs. Private
If a data member should have both trivial write access and trivial read access from outside the class, it should be public. Otherwise, it should be protected or private.

## Class/Struct Members - Order of Declaration
The order of declaration should be public first, followed by protected, and finally private.
The secondary order of declaration should be:
- Member types
- Member data
- Constructors
- Destructor
- Member functions
- Operators
