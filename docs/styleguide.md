# Project Guidestar Style Guide

### Includes
Usage
- Angle brackets <> when including external files.
- Quotations "" when including internal files.
- Use relative filepaths only when the file is in the same top-level directory (the same subdirectory of source). Otherwise, use absolute filepaths.

Include Order
- Always #include internal files before external files.

### Header Guards

Use **#ifndef**
The preprocessor define should be the name of the file in all capital letters, prefixed by two underscores.
`component_list.h`:
```
#ifndef __COMPONENT_LIST_H
#define __COMPONENT_LIST_H

...

#endif
```

### Naming
**snake_case** for file names, variables, and functions
".h" extension for headers and ".cpp" extension for source files

- const variables, enums, defines, usings, constexpr should be **ALL_CAPS**
- In general, type names should be **PascalCase**
- Utility struct names should be **snake_case**

### Class Declaration Order
Order should be:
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

### Curly Brackets
You should open them on the same line. Put a space before them.
```cpp
// do
if () {
}
```
```cpp
// don't
if ()
{
}
```
