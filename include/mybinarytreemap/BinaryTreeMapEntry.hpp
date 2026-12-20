#ifndef COLLECTIONS_ENTRY_HPP
#define COLLECTIONS_ENTRY_HPP

#include <concepts>
#include "Color.hpp"

/**
 * @brief An entry in a map.
 *
 * @tparam T Must be totally ordered.
 *
 * @invariant If `parent` then `parent->left == this` or `parent->right == this`.
 * @invariant If `left` then `left->parent == this`.
 * @invariant If `right` then `right->parent == this`.
 */
template <std::totally_ordered T, typename F>
struct BinaryTreeMapEntry {

    T key;
    F value;
    Color color;
    BinaryTreeMapEntry<T, F>* parent;
    BinaryTreeMapEntry<T, F>* left;
    BinaryTreeMapEntry<T, F>* right;

    /**
     * @brief Constructs an entry.
     *
     * @post `color == red`
     * @post The created entry has no children.
     */
    BinaryTreeMapEntry(const T& key, const F& value, BinaryTreeMapEntry<T, F>* parent) :
        key(key), value(value), color(Red), parent(parent), left(nullptr), right(nullptr)
    {}

};

#endif //COLLECTIONS_ENTRY_HPP