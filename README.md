# Collections

![Learning](https://img.shields.io/badge/learning-blue)

A collection of my implementations of some data structures.<br>
This project and the individual subprojects were built as part of a learning exercise.<br> The project gave me practical experience with:

- Data structures and there inner workings
- Memory management in C++
- Templating and concepts in C++
- Abstraction and Doxygen documentation
- Contractual programming 
- Building tools, `Make` and `CMake`
- Testing with GoogleTest
- GitHub Actions/CI
- Sharing of libraries in C++

[See also](https://fil187.github.io/Collections/) the documentation for this project.

## Projects

This repo groups up and builds upon the following projects:

- [MyString](https://github.com/fil187/MyString)
- [MyVector](https://github.com/fil187/MyVec)
- [MyDeque](https://github.com/fil187/MyDeque)
- [MyLinkedList](https://github.com/fil187/MyLinkedList)
- [MyHashSet](https://github.com/fil187/MyHashSet)
- [MyHashMap](https://github.com/fil187/MyHashMap)
- [MyBinaryTreeSet](https://github.com/fil187/MyBTreeSet)
- [MyBinaryTreeMap](https://github.com/fil187/MyBTreeMap)
- [MyHeap](https://github.com/fil187/MyHeap)

## Requirements

- c++ 20
- CMake 3.20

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