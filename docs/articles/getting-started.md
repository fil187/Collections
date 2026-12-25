# Getting started

## Requirements

- C++ 20
- `CMake` version 3.20

## Using the library

Adding collections as a submodule

```bash
# in the root directory or you project
$ git submodule add https://github.com/fil187/Collections.git external/Collections
```

In your project's `CMakeLists.txt` add the lines:

```CMake
# replace MyApplication with the name of your project.

add_subdirectory(external/Collections)

add_executable(MyApplication main.cpp)

target_link_libraries(MyApplication PRIVATE Collections)
```

## Testing

```bash
# in the root of the project
$ cmake -S . -B build
$ cmake --build build
```

```bash
# in the root of the project
$ ctest --test-dir build --output-on-failure
```