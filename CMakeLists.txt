cmake_minimum_required(VERSION 3.20)

project(Collections LANGUAGES CXX)

add_library(Collections INTERFACE
        include/mystring/MyString.hpp
        include/myvector/MyVector.hpp
        include/mydeque/MyDeque.hpp
        include/mylinkedlist/MyLinkedList.hpp
        include/myhashset/MyHashSet.hpp
        include/myhashmap/MyHashMap.hpp
        include/mybinarytreeset/MyBinaryTreeSet.hpp
        include/mybinarytreemap/MyBinaryTreeMap.hpp
        include/myheap/MyHeap.hpp
)

target_include_directories(Collections
        INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(Collections
        INTERFACE
        cxx_std_20
)

enable_testing()
add_subdirectory(tests)