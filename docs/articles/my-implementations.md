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
The reallocation operation is *O(n)* time complexity but because we double the capacity each time operation is *O(1)* amortized per push.

## MyVector

A heap allocated, scalable collection of any type **T**.
This implementation can be seen as an expansion of my `String` implementation.

## MyDeque

A heap allocated collection of any type **T**, scalable in both ends.
This implementation can be seen as an expansion of my `Vector` implementation but in additions of the push and pop operations performed at the end of the stack, it can also push and pop at the front in constant time.
In the vector implementation the *first* element is at index *`0`* and the *`ith`* element is at index *`i - 1`*.
This is why the vector implementation can only be scaled from the back.
In the queue implementation the first element is situated at index **head** with `0 <= head < capacity`, the **`ith`** index is situated at `(head + i) mod capacity`.

- **`push_front`**: `head = (head - 1) mod capacity`, `size = size + 1` the element is stored at index `head`
- **`pop_front`**: `head = (head + 1) mod capacity`, `size = size - 1`
- **`push_back`**: element is stored at index`(head + size) mod capacity`, then the size is increased
- **`pop_back`**: `size = size - 1`

Since the size determines the number of stored elements in the array, the data is reallocated once `size == capacity`.

## MyLinkedList

A heap allocated scalable doubly linked list. 
This class implements methods similar to the `Deque` ie: it can be scaled from both ends.
A doubly linked list is a sequence of nodes holding data of any type **T** as well as information about the previous and next nodes.
The first node cold the **head** and the last node is called the **tail**.
The *`ith`* element in the list is the data stored in the *`ith`* connected node *starting from the head*.
This implementation does not need to be reallocated since it does not rely on an underlying data array.
Accessing the *`nth`* element in the list is *O(n)* complexity compared to *O(1)* for an array implementation of a list.

## MyHashSet

A mutable robin hood implementation of a hashset.
The robin hood implementation is an extension of the linear probing implementation.
In case of collision *(the index corresponding with the hash is already occupied)* the linear probing implementation searches right *(modulo capacity)* for an empty index.
The robin hood implementation follows the same principles, but also keeps in mind the displacement of an entry regarding the hash index.
With the linear probing implementation it is possible to have values that are at probing distance 0 of the hash index while also having values that are at probing distance n of the hash index.
The robin hood implementation aims to have a minimized probing distance with the hash index for all stored values.
For insertion operations in case of collision, it searches right *(modulo capacity)* if it encounters an entry **E** with `E.distance < current_distance` the **current_value** gets inserted with **current_distance** and the algorithm continues with `current_value = E.value` and `current_distance = E.distance`.
The operation ends when an empty slot is found.

A hashset then guarantees:

- Search, insert and delete time complexity: *O(1)*
- Uniqueness of elements *(set rules)*

## MyHashMap

A mutable robin hood implementation of a hashmap. This implementation is an extension of the hashset implementation, where an entry has a key *(which determines it's index)* and a value.

## MyBinaryTreeSet

A red black binary search tree set implementation. 
This implementation of a set is an extension of a traditional binary search tree.
In a traditional binary search tree, for each node *N*, the left node has a value less than the value of *N*, and the right node has a value greater than the value of *N*.
This implementation allows us to store elements in a structured way and simple algorithms for insert, search and delete operations.
A binary search tree operation's time complexity depends on the structure of the tree, operations on a tree where the tree is a chain.
This *extremely* unbalanced tree can be formed by inserting values in increasing or decreasing order, and have operation's worst case time complexity *O(n)*
The red black binary search tree implementation expands the binary search tree implementation by *coloring* the nodes.
There are rules that the tree must follow regarding the nodes:

- The root is black.
- A red node does not have a red child.
- All leaves are black.

As a result the tree guarantees:
    
- Every path from a given node to it's descendent leaves contain the same amount of black nodes.
- Search, insert and delete time complexity are *O(log n)*

After mutation *(insert or delete operations)* the tree may no longer respect the invariants and needs to be fixed.

## MyBinaryTreeMap

A red black binary search tree map implementation.
This implementation is an extension of the red black binary tree set implementation, where an entry has a key *(which determines it's index)* and a value.

## MyHeap