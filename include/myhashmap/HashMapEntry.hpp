#ifndef COLLECTIONS_ENTRY_HPP
#define COLLECTIONS_ENTRY_HPP

#include <cstddef>
#include "State.hpp"
#include "HashMapKeyConcept.hpp"

/**
 * @brief An entry in a map.
 */
template <HashMapKey T, HashMapValue F>
struct HashMapEntry {
    T key;
    F value;
    State state;
    size_t distance;

    /**
     * @brief Constructs an empty entry.
     */
    HashMapEntry():
        state(Empty), distance(0)
    {}
};

#endif //COLLECTIONS_ENTRY_HPP