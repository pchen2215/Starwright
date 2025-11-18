# Guidestar 3714 Code Style Guide

### Includes
Usage
- Angle brackets <> when including external files.
- Quotations "" when including internal files.

Include Order
- Headers should be #included in three categories based on where the header file is located relative to the file of inclusion.
1. The same directory or a lower-level directory.

### Header Guards

Use **#ifndef**
The preprocessor define should be the name of the file in all capital letters, prefixed by two underscores.
It can also be the name of the primary class/struct, along with namespaces, with the same formatting.
`my_file.h`:
```
#ifndef __MY_FILE_H
#define __MY_FILE_H

...

#endif
```

### Class Declaration Order
Generally, the order should be:
- friends
- public data members
- public functions
- protected data members
- protected functions
- private data members
- private functions

### Assertions
Any individual assert() statement should have O(1) time complexity.

### Indentation
Use 4-space indents.
