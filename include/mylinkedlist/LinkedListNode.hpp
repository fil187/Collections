#ifndef COLLECTIONS_MYNODE_HPP
#define COLLECTIONS_MYNODE_HPP

#include <stdexcept>

/**
 * @brief A node in a doubly linked list.
 *
 * @invariant If `previous` then `previous->next == this`.
 * @invariant If `next` then `next->previous == this`.
 */
template <typename T>
struct LinkedListNode {

    T value;
    LinkedListNode<T>* next;
    LinkedListNode<T>* previous;

    /**
     * @brief Constructs a node storing `value`.
     */
    LinkedListNode(T value) :
        value(value), next(nullptr), previous(nullptr)
    {}

    /**
     * @brief Constructs a node storing `value` following the node `previous`.
     *
     * @post This node and previous follow the invariant.
     */
    LinkedListNode(T value, LinkedListNode<T>* previous) :
        value(value), next(nullptr), previous(previous)
    {
        previous->next = this;
    }

    /**
     * @brief Constructs a node storing `value` following the node `previous` and preceading `next`.
     *
     * @post This node and `previous` follow the invariant.
     * @post This node and `next` follow the invariant.
     */
    LinkedListNode(T value, LinkedListNode<T>* next, LinkedListNode<T>* previous) :
        value(value), next(next), previous(previous)
    {
        next->previous = this;
        previous->next = this;
    }

};


#endif //COLLECTIONS_MYNODE_HPP
