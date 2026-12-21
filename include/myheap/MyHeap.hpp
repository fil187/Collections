#ifndef COLLECTIONS_MYHEAP_HPP
#define COLLECTIONS_MYHEAP_HPP

#include <cstddef>
#include <stdexcept>


/**
 * A dynamically allocated priority queue.
 * @brief Min-Heap implementation.
 *
 * @tparam T Must be totally ordered.
 *
 * @invariant `capacity > 0`
 * @invariant `size <= capacity`
 * @invariant `data != nullptr`
 * @invariant `size` is always greater than 25% of capacity iff `capacity <= DEFAULT_CAPACITY`
 * @invariant data points to an allocated array of exactly `capacity` elements `T`.
 * @invariant every parent node has a value less than or equal to its children,
 *            `data[k] <= data[2k + 1]` and `data[k] <= data[2k + 2]`
 * @invariant minimum value in the heap is first in the queue (at the root)
 */
template <std::totally_ordered T>
class MyHeap {

    T* data;
    size_t capacity;
    size_t size;

    static constexpr size_t DEFAULT_CAPACITY = 128;

public:

    /**
     * @brief Construct an empty heap with the default capacity.
     *
     * @throw std::bad_alloc if the allocation fails
     */
    MyHeap() :
        MyHeap(DEFAULT_CAPACITY)
    {}

    /**
     * @brief Construct an empty heap with the specified capacity.
     *
     * @param capacity The initial number of elements that can be stored without reallocation.
     * @throw std::invalid_argument if `capacity == 0`
     * @throw std::bad_alloc if the allocation fails
     */
    MyHeap(size_t capacity) :
        capacity(capacity), size(0)
    {
        if (capacity == 0)
            throw std::invalid_argument("capacity must be greater than 0");

        data = new T[capacity];
    }

    /**
     * Constructs a heap containing copies of the elements in `source`.
     * @brief Copy Constructor.
     *
     * @par Complexity
     *      O(m)
     *
     * @throw std::bad_alloc if the allocation fails
     * @param source The heap whose contents are copied into this heap.
     */
    MyHeap(const MyHeap<T>& source) :
        capacity(source.capacity), size(source.size)
    {
        data = new T[source.capacity];
        std::copy(source.data, source.data + source.size, data);
    }

    /**
     * @note Move operations are intentionally disabled because
     *       this container's invariants do not permit a moved-from state.
     */
    MyHeap(MyHeap&&) = delete;

    /**
     * @note Move operations are intentionally disabled because
     *       this container's invariants do not permit a moved-from state.
     */
    MyHeap& operator=(MyHeap&&) = delete;

    /**
     * Replaces the contents of this heap with those of `source`.
     * @brief Copy Assignment Operator.
     *
     * @par Complexity
     *      Worst case O(n)
     *
     * @throw std::bad_alloc if the allocation fails
     *
     * @post The contents of this heap are equal to `source`.
     * @post The length of this heap equals the length of `source`.
     */
    MyHeap<T>& operator=(const MyHeap<T>& source) {
        if (this == &source)
            return *this;

        T* new_data = new T[source.capacity];
        delete[] data;
        data = new_data;
        capacity = source.capacity;
        size = source.size;

        std::copy(source.data, source.data + source.size, data);

        return *this;
    }

    /**
     * @return The number of stored elements.
     */
    size_t length() const {
        return size;
    }

    /**
     * @brief Adds the element to this heap.
     *
     * @par Complexity
     *      O(log n)
     *
     * @post The length of this heap is increased by 1.
     * @post The rest of the heap remains unchanged.
     */
    void push(const T& value) {
        if (size == capacity)
            resize(2 * capacity);

        data[size++] = value;
        swim(size - 1);
    }

    /**
     * @brief Removes the smallest element in the heap.
     *
     * @par Complexity
     *      O(log n)
     *
     * @throw std::out_of_range if the heap is empty
     * @return The smallest element in the heap.
     *
     * @post The length of this heap is decreased by 1.
     * @post All elements different from the returned element
     *       initially present in the set are still present in the same number.
     */
    T pop() {
        if (size == 0)
            throw std::out_of_range("can not pop on an empty heap");

        T value = data[0];
        data[0] = data[--size];
        sink(0);

        if (capacity > DEFAULT_CAPACITY && size <= capacity / 4)
            resize(capacity / 2);

        return value;
    }

    /**
     * @throw std::out_of_range if the heap is empty
     * @return the last element (first out) of the queue
     */
    const T& peek() const {
        if (size == 0)
            throw std::out_of_range("can not peek on an empty list");

        return data[0];
    }

    ~MyHeap() {
        delete[] data;
    }

private:

    /**
     * @par Complexity
     *      O(n)
     *
     * @throw std::bad_alloc if the allocation fails
     *
     * @pre `new_capacity > 0`
     * @post The contents of this heap are unchanged
     * @post The capacity of this heap is equal to new_capacity
     */
    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];
        std::copy(data, data + size, new_data);
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    /**
     * @return The index of the parent of `data[index]`
     *
     * @pre `index != 0`
     * @pre index is in bounds.
     */
    static size_t get_parent(size_t index) {
        if (index % 2 == 0)
            return (index / 2) - 1;
        else
            return index / 2;
    }

    /**
     * @warning This function does not guaranty that the left child exist.
     *
     * @return The index of the left child of the element at `index`.
     */
    static size_t get_left_child(size_t index) {
        return 1 + 2 * index;
    }

    /**
     * @warning This function does not guaranty that the right child exist.
     *
     * @return the index of the right child of the element at `index`.
     */
    static size_t get_right_child(size_t index) {
        return 2 + 2 * index;
    }

    /**
     * @par Complexity
     *      O(log n)
     *
     * @pre `index != 0`
     */
    void swim(size_t index) {
        size_t parent_index = get_parent(index);
        while (index != 0 && data[parent_index] > data[index]) {
            std::swap(data[parent_index], data[index]);
            index = parent_index;
            if (index != 0)
                parent_index = get_parent(index);
        }
    }

    /**
     * @par Complexity
     *      O(log n)
     *
     * @pre `index < size`
     */
    void sink(size_t index) {
        size_t furthest_child = index;
        size_t left_child = get_left_child(index);
        if (left_child < size && data[left_child] < data[furthest_child])
            furthest_child = left_child;
        size_t right_child = get_right_child(index);
        if (right_child < size && data[right_child] < data[furthest_child])
            furthest_child = right_child;
        if (furthest_child != index) {
            std::swap(data[index], data[furthest_child]);
            sink(furthest_child);
        }
    }

};

#endif //COLLECTIONS_MYHEAP_HPP