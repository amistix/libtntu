# libtntu
A C++23 library for interacting with the [TNTU distance learning platform](https://dl.tntu.edu.ua).

# Requirements
    * C++23 compiler
    * CMake 3.20+
    * Git

# Building
Clone the library:
```bash
git clone --recurse-submodules https://github.com/amistix/libtntu.git
cd libtntu
```
Build the library:
```bash
cmake -S . -B build
cmake --build  build
```

# Usage
Include the required headers and link against libtntu in your CMake project.
```cpp
#include <tntu/api.h>
```

# License
The project is licensed under the GNU GPL v3.0. See LICENSE for details.
