#ifndef COLLECTIONS_ENTRY_HPP
#define COLLECTIONS_ENTRY_HPP

#include <cstddef>
#include "HashSetKeyConcept.hpp"
#include "State.hpp"

/**
 * @brief An entry in a set.
 */
template <HashSetKey T>
struct HashSetEntry {

    T value;
    State state;
    size_t distance;

    /**
     * @brief Constructs an empty entry.
     */
    HashSetEntry():
        state(Empty), distance(0)
    {}
};

#endif //COLLECTIONS_ENTRY_HPP