#ifndef COLLECTIONS_ENTRY_HPP
#define COLLECTIONS_ENTRY_HPP

#include <concepts>
#include "Color.hpp"

/**
 * @brief An entry in a set.
 *
 * @tparam T Must be totally ordered.
 *
 * @invariant If `parent` then `parent->left == this` or `parent->right == this`.
 * @invariant If `left` then `left->parent == this`.
 * @invariant If `right` then `right->parent == this`.
 */
template <std::totally_ordered T>
struct BinaryTreeSetEntry {

    T value;
    Color color;
    BinaryTreeSetEntry<T>* parent;
    BinaryTreeSetEntry<T>* left;
    BinaryTreeSetEntry<T>* right;

    /**
     * @brief Constructs an entry.
     *
     * @post `color == red`
     * @post The created entry has no children.
     */
    BinaryTreeSetEntry(const T& value, BinaryTreeSetEntry<T>* parent) :
        value(value), color(Red), parent(parent), left(nullptr), right(nullptr)
    {}

};

#endif //COLLECTIONS_ENTRY_HPP