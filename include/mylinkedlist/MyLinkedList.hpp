#ifndef COLLECTIONS_MYLINKEDLIST_HPP
#define COLLECTIONS_MYLINKEDLIST_HPP

#include <stdexcept>
#include "LinkedListNode.hpp"

/**
 * @brief A mutable doubly linked list implementation.
 *
 * @invariant `length == 0` iff `head == nullptr` and `tail == nullptr`
 * @invariant `length == 1` iff `head == tail != nullptr`
 * @invariant head points to the unique first node of the linked list.
 * @invariant tail points to the unique last node of the linked list.
 * @invariant If `head` then `head->previous == nullptr`.
 * @invariant If `tail` then `tail->next == nullptr`.
 * @invariant `head` and `tail` belong to the same connected chain of nodes.
 * @invariant Starting from head and repeatedly following `next` reaches exactly length nodes and ends at tail.
 * @invariant Starting from tail and repeatedly following `previous` reaches exactly length nodes and ends at head.
 * @invariant The `ith` node stores the `ith` element.
 * @invariant For `0 <= i < length`, the `ith` node is accessed by following `next` i times starting from head.
 * @invariant For `0 <= i < length`, the `ith` node is accessed by following `previous` `length - i` times starting from tail.
 */
template <typename T>
class MyLinkedList {

    LinkedListNode<T>* head;
    LinkedListNode<T>* tail;
    size_t length;

public:

    /**
     * @brief Construct an empty list.
     */
    MyLinkedList() :
        head(nullptr), tail(nullptr), length(0)
    {}

    /**
     * Constructs a list containing copies of the elements in `source`.
     * @brief Copy Constructor.
     *
     * @par Complexity
     *      O(m)
     *
     * @throw std::bad_alloc if the allocation fails
     * @param source The list whose contents are copied into this list.
     */
    MyLinkedList(const MyLinkedList& source) :
        length(0)
    {
        for (LinkedListNode<T>* node = source.head; node != nullptr; node = node->next)
            push_back(node->value);
    }

    /**
     * Constructs a list containing copies of the elements in `source`.
     * @brief Move Constructor.
     *
     * @post All allocated memory owned by `source` are now owned by this list.
     * @post `source` no longer owns the allocated memory.
     */
    MyLinkedList(MyLinkedList<T>&& source) noexcept :
        head(source.head), tail(source.tail), length(source.length)
    {
        source.head = nullptr;
        source.tail = nullptr;
        source.length = 0;
    }

    /**
     * @par Complexity
     *      O(n)
     *
     * @throw std::out_of_range if i greater than or equal to the length of this list.
     * @return the element at the specified index.
     */
    T& operator[] (const size_t idx) {
        if (idx >= length)
            throw std::out_of_range("index out of range");

        if (idx <= (length >> 1)) {
            LinkedListNode<T>* node = head;
            for (size_t i = 0; i < idx; i++)
                node = node->next;
            return node->value;
        } else {
            LinkedListNode<T>* node = tail;
            for (size_t i = length - 1; i > idx; i--)
                node = node->previous;
            return node->value;
        }
    }

    /**
     * Replaces the contents of this list with those of `source`.
     * @brief Copy Assignment Operator.
     *
     * @par Complexity
     *      Best case O(1)
     *      Worst case O(n + m)
     *
     * @throw std::bad_alloc if the allocation fails
     *
     * @post The contents of this list are equal to `source`.
     * @post The length of this list equals the length of `source`.
     */
    MyLinkedList<T>& operator=(const MyLinkedList<T>& source) {
        if (this == &source)
            return *this;
        tail = nullptr;
        while (head) {
            LinkedListNode<T>* next(head->next);
            delete head;
            head = next;
        }
        length = 0;
        for (LinkedListNode<T>* node = source.head; node != nullptr; node = node->next)
            push_back(node->value);
        return *this;
    }


    /**
     * Replaces the contents of this list with those of `source`.
     * @brief Move Assignment Operator.
     *
     * @post All allocated memory owned by `source` are now owned by this list.
     * @post `source` no longer owns the allocated memory.
     */
    MyLinkedList<T>& operator=(MyLinkedList<T>&& source) noexcept {
        if (this == &source)
            return *this;
        tail = nullptr;
        while (head) {
            LinkedListNode<T>* next(head->next);
            delete head;
            head = next;
        }
        head = source.head;
        tail = source.tail;
        length = source.length;
        source.head = nullptr;
        source.tail = nullptr;
        source.length = 0;
        return *this;
    }

    /**
     * @brief Adds the element at the end of the list.
     *
     * @par Complexity
     *      O(1)
     *
     * @post The length of this list is increased by 1.
     * @post The newly inserted node becomes the last node of the list.
     * @post `tail->value == value`
     * @post All elements that were in the list before the call retain their relative order.
     *       For each `0 <= i < size - 1` the element at index i is unchanged.
     */
    void push_back(T value) {
        if (length != 0) {
            LinkedListNode<T>* node = new LinkedListNode(value, tail);
            tail = node;
        } else {
            LinkedListNode<T>* node = new LinkedListNode(value);
            head = node;
            tail = node;
        }
        length += 1;
    }

    /**
     * @brief Adds the element at the start of the list.
     *
     * @par Complexity
     *      O(1)
     *
     * @post The length of this list is increased by 1.
     * @post The newly inserted node becomes the first node of the list.
     * @post `head->value == value`
     * @post All elements that were in the list before the call retain their relative order.
     *       For each `0 <= i < size - 1` the element at index `i + 1` is the same as the element at index `i` before the operation.
     */
    void push_front(T value) {
        if (length != 0) {
            LinkedListNode<T>* node = new LinkedListNode(value);
            node->next = head;
            head->previous = node;
            head = node;
        } else {
            LinkedListNode<T>* node = new LinkedListNode(value);
            head = node;
            tail = node;
        }
        length += 1;
    }

    /**
     * @brief Removes the last element of the list.
     *
     * @par Complexity
     *      O(1)
     *
     * @throw std::out_of_range if the list is empty
     * @return The value of the removed node.
     *
     * @post The length of this list is decreased by 1.
     * @post For each `0 <= i < size`, the element at index i is the same as before the operation.
     */
    T pop_back() {
        if (length == 0)
            throw std::out_of_range("can not pop from empty list");

        T result = tail->value;
        if (length > 1) {
            LinkedListNode<T>* previous = tail->previous;
            delete tail;
            tail = previous;
            tail->next = nullptr;
        } else {
            delete head;
            head = nullptr;
            tail = nullptr;
        }
        length -= 1;
        return result;
    }

    /**
     * @brief Removes the first element of the list.
     *
     * @par Complexity
     *      O(1)
     *
     * @throw std::out_of_range if the list is empty
     * @return The value of the removed node.
     *
     * @post The length of this list is decreased by 1.
     * @post For each `0 <= i < size`, the element at index `i` is the same as the element at index `i + 1` before the operation.
     */
    T pop_front() {
        if (length == 0)
            throw std::out_of_range("can not pop from empty list");

        T result = head->value;
        if (length > 1) {
            LinkedListNode<T>* next = head->next;
            delete head;
            head = next;
            head->previous = nullptr;
        } else {
            delete head;
            head = nullptr;
            tail = nullptr;
        }
        length -= 1;
        return result;
    }

    /**
     * @return The number of stored elements.
     */
    size_t len() {
        return length;
    }

    /**
     * @par Complexity
     *      O(n)
     *
     * @post All space allocated by this object is freed.
     */
    ~MyLinkedList() {
        tail = nullptr;
        while (head) {
            LinkedListNode<T>* next(head->next);
            delete head;
            head = next;
        }
    }

};

#endif //COLLECTIONS_MYLINKEDLIST_HPP
