find_package(GTest REQUIRED)

add_executable(CollectionTests
        MyStringTests.cpp
        MyVectorTests.cpp
        MyDequeTests.cpp
        MyLinkedListTests.cpp
        MyHashSetTests.cpp
        MyHashMapTests.cpp
        MyBinaryTreeSetTests.cpp
        MyBinaryTreeMapTests.cpp
        MyHeapTests.cpp
)

target_link_libraries(CollectionTests
        PRIVATE
        Collections
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(CollectionTests
        XML_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/test-results"
)