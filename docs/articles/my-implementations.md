# My Implementations

### About

As previously stated this project is part of a learning exercise.
This page contains information over the development of each subproject, such as explanations of what I learned and extra metrial I used.

### Extra learning material and AI

All code in this project was written by me. `g++` compilation errors and some code snippets where sent to AI to understand / identify issues in my implementations.
Other extra material where used such as the example implementation of [GeeksforGeeks](https://www.geeksforgeeks.org/).

## MyString

A heap allocated, scalable collection of chars.
The implementation stores the data into a non-null char pointer with known *`capacity`*.
The number of valid elements stored in our data array is also stored in *`size`*.
The string can grow and shrink from the back with the *`push`* and *`pop`* operations.
Once the *`size`* reaches *`capacity`* a new data array is allocated with length *`capacity*2`* then the data is copied into the new array, and then the old array is freed.
The reallocation operation is O(n) time complexity but because we double the capacity each time operation is O(1) amortized per push.

## MyVector

A heap allocated, scalable collection of any type **T**.
This implementation can be seen as an expansion of my `String` implementation.

## MyDeque

A heap allocated collection of any type **T**, scalable in both ends.
This implementation can be seen as an expansion of my `Vector` implementation but in additions of the push and pop operations performed at the end of the stack, it can also push and pop at the front in constant time.
In the vector implementation the **first** element is at index **0** and the **i***th* element is at index **i**.
This is why the vector implementation can only be scaled from the back.
In the queue implementation the first element is situated at index **head** with `0 <= head < capacity`, the **i***th* index is situated at `(head + i) mod capacity`.

- **`push_front`**: `head = (head - 1) mod capacity`, `size = size + 1` the element is stored at index `head`
- **`pop_front`**: `head = (head + 1) mod capacity`, `size = size - 1`
- **`push_back`**: element is stored at index`(head + size) mod capacity`, then the size is increased
- **`pop_back`**: `size = size - 1`

Since the size determines the number of stored elements in the array, the data is reallocated once `size == capacity`.

## MyLinkedList

A heap allocated scalable doubly linked list. this class implements methods similar to the `Deque` ie: it can be scaled from both ends.
A doubly linked list is a sequence of nodes holding data of any type **T** as well as information about the previous and next nodes.
The first node cold the **head** and the last node is called the **tail**.
The **i***th* element in the list is the data stored in the **i***th* connected node *starting from the head*.
This implementation does not need to be reallocated since it does not rely on an underlying data array.
Accessing the **n***th* element in the list is O(n) complexity compared to O(1) for an array implementation of a list.

## MyHashSet

## MyHashMap

## MyBinaryTreeSet

## MyBinaryTreeMap

## MyHeap