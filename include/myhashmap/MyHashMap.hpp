#ifndef COLLECTIONS_MYHASHMAP_HPP
#define COLLECTIONS_MYHASHMAP_HPP

#include <cstddef>
#include <stdexcept>
#include "HashMapEntry.hpp"
#include "State.hpp"
#include "HashMapKeyConcept.hpp"

/**
 * @brief A mutable robin hood implementation of a hash map.
 *
 * @invariant `capacity > 0`
 * @invariant `size <= capacity`
 * @invariant `data != nullptr`
 * @invariant `capacity` is a power of 2
 * @invariant `size` is always less than 85% of capacity.
 * @invariant `size` is always greater than 25% of capacity iff `capacity <= DEFAULT_CAPACITY`.
 * @invariant Each value is contained in the set at most once.
 * @invariant data points to an allocated array of exactly `capacity` elements `Entry<T, F>`.
 * @invariant For every occupied entry in data with index `i`,
 *            `(hash(key) & (capacity - 1) + distance) mod capacity == i`
 */
template <HashMapKey T, HashMapValue F>
class MyHashMap {

    HashMapEntry<T, F>* data;
    size_t capacity;
    size_t size;
    static constexpr size_t DEFAULT_CAPACITY = 128;

public:

    /**
     * @brief Construct an empty map with the default capacity.
     *
     * @throw std::bad_alloc if the allocation fails.
     */
    MyHashMap() :
        MyHashMap(DEFAULT_CAPACITY)
    {}

    /**
     * @brief Construct an empty map with the specified capacity.
     *
     * @param capacity The initial number of elements that can be stored without reallocation.
     * @throw std::invalid_argument if `capacity == 0`.
     * @throw std::invalid_argument if capacity is not a power of 2.
     * @throw std::bad_alloc if the allocation fails.
     */
    explicit MyHashMap(size_t capacity) :
        capacity(capacity), size(0)
    {
        if (capacity == 0)
            throw std::invalid_argument("capacity must be greater than 0");
        if ((capacity & (capacity - 1)) != 0)
            throw std::invalid_argument("capacity must be power of 2");

        data = new HashMapEntry<T, F>[capacity];
    }

    /**
     * @note Copying is disabled because the container owns dynamically
     *       allocated storage and does not implement deep-copy semantics.
     */
    MyHashMap(const MyHashMap&) = delete;

    /**
     * @note Copying is disabled because the container owns dynamically
     *       allocated storage and does not implement deep-copy semantics.
     */
    MyHashMap& operator=(const MyHashMap&) = delete;

    /**
     * @note Move operations are intentionally disabled because
     *       this container's invariants do not permit a moved-from state.
     */
    MyHashMap(MyHashMap&&) = delete;

    /**
     * @note Move operations are intentionally disabled because
     *       this container's invariants do not permit a moved-from state.
     */
    MyHashMap& operator=(MyHashMap&&) = delete;

    /**
     * @return The number of elements currently stored in the map.
     */
    size_t length() const {
        return size;
    }

    /**
     * @par Complexity
     *      Worst case O(n)
     *      Average case O(1)
     *
     * @note Average-case complexity assumes a well-distributed hash function.
     *
     * @throw std::bad_alloc if the allocation fails.
     *
     * @post The size of the map is increased by 1 iff the key was not already present.
     * @post The key is present in the map, `key` is associated with `value`.
     * @post All key-value pairs, where the key is different to `key`, initially present in the map are still present.
     */
    void insert(const T& key, const F& value) {

        if (size * 100  >= capacity * 85)
            resize(capacity * 2);

        T current_key = key;
        F current_value = value;
        size_t hash = std::hash<T>{}(key);
        size_t idx = hash & (capacity - 1);
        size_t distance = 0;

        while (true) {
            if (data[idx].state == Empty) {
                data[idx].key = current_key;
                data[idx].value = current_value;
                data[idx].state = Occupied;
                data[idx].distance = distance;
                size += 1;
                return;
            } else if (data[idx].key == current_key) {
                data[idx].value = value;
                return;
            } else if (data[idx].distance < distance) {
                std::swap(current_key, data[idx].key);
                std::swap(current_value, data[idx].value);
                std::swap(distance, data[idx].distance);
            } else {
                idx = (idx + 1) & (capacity - 1);
                distance += 1;
            }
        }
    }

    /**
     * @par Complexity
     *      Worst case O(n)
     *      Average case O(1)
     *
     * @note Average-case complexity assumes a well-distributed hash function.
     *
     * @return true if the key is present in the map, otherwise false.
     */
    bool contains_key(const T& key) const {

        size_t hash = std::hash<T>{}(key);
        size_t idx = hash & (capacity - 1);
        size_t distance = 0;

        for (size_t i = idx; i < idx + capacity; i++) {

            const HashMapEntry<T, F>& entry = data[i & (capacity - 1)];

            if (entry.state == Empty)
                return false;

            if (entry.state == Occupied && entry.key == key)
                return true;

            if (entry.state == Occupied && entry.distance < distance)
                return false;

            distance += 1;
        }

        return false;
    }

    /**
     * @par Complexity
     *      Worst case O(n)
     *      Average case O(1)
     *
     * @note Average-case complexity assumes a well-distributed hash function.
     *
     * @throw std::bad_alloc if the allocation fails.
     * @return True if the key was successfully removed, otherwise false.
     *
     * @post The size of this map is decreased by 1 iff the function returns true.
     * @post `key` is not in the map.
     * @post All key-value pairs where key is not `key` remain in the map.
     */
    bool remove(const T& key) {

        if (capacity > DEFAULT_CAPACITY && size * 100  < capacity * 25)
            resize(capacity / 2);

        size_t hash = std::hash<T>{}(key);
        size_t idx = hash & (capacity - 1);
        size_t distance = 0;

        for (size_t i = idx; i < idx + capacity; i++) {

            const HashMapEntry<T, F>& entry = data[i & (capacity - 1)];

            if (entry.state == Empty)
                return false;

            if (entry.state == Occupied && entry.key == key) {
                size_t j = (i + 1) & (capacity - 1);
                data[i & (capacity - 1)].state = Empty;
                size -= 1;

                while (data[j].state == Occupied && data[j].distance > 0) {
                    std::swap(data[(j - 1) & (capacity - 1)], data[j]);
                    data[(j - 1) & (capacity - 1)].distance -= 1;
                    j = (j + 1) & (capacity - 1);
                }

                return true;
            }

            if (entry.state == Occupied && entry.distance < distance)
                return false;

            distance += 1;
        }

        return false;
    }

    /**
     * @par Complexity
     *      Worst case O(n)
     *      Average case O(1)
     *
     * @note Average-case complexity assumes a well-distributed hash function.
     *
     * @throw std::out_of_range if `key` is not present in the map.
     * @return A reference to the value associated with `key`.
     */
    F operator[](const T& key) const {

        size_t hash = std::hash<T>{}(key);
        size_t idx = hash & (capacity - 1);
        size_t distance = 0;

        for (size_t i = idx; i < idx + capacity; i++) {

            const HashMapEntry<T, F>& entry = data[i & (capacity - 1)];

            if (entry.state == Empty)
                throw std::out_of_range("entry does not exist");

            if (entry.state == Occupied && entry.key == key)
                return entry.value;

            if (entry.state == Occupied && entry.distance < distance)
                throw std::out_of_range("entry does not exist");

            distance += 1;
        }

        throw std::out_of_range("entry does not exist");
    }

    ~MyHashMap() {
        delete[] data;
    }

private:

    /**
     * @par Complexity
     *      O(n)
     *
     * @throw std::bad_alloc if the allocation fails.
     *
     * @pre `new_capacity > 0`
     * @post All key-value pairs initially present in the map are still present.
     * @post The capacity of this map is equal to new_capacity.
     */
    void resize(size_t new_capacity) {

        HashMapEntry<T, F>* new_data = new HashMapEntry<T, F>[new_capacity];

        for (size_t i = 0; i < capacity; i++) {

            if (data[i].state == Empty)
                continue;

            T current_key = data[i].key;
            F current_value = data[i].value;
            size_t hash = std::hash<T>{}(current_key);
            size_t idx = hash & (new_capacity - 1);
            size_t distance = 0;

            while (true) {
                if (new_data[idx].state == Empty) {
                    new_data[idx].key = current_key;
                    new_data[idx].value = current_value;
                    new_data[idx].state = Occupied;
                    new_data[idx].distance = distance;
                    break;
                } else if (new_data[idx].distance < distance) {
                    std::swap(current_key, new_data[idx].key);
                    std::swap(current_value, new_data[idx].value);
                    std::swap(distance, new_data[idx].distance);
                } else {
                    idx = (idx + 1) & (new_capacity - 1);
                    distance += 1;
                }
            }
        }

        HashMapEntry<T, F>* old_data = data;
        data = new_data;
        capacity = new_capacity;
        delete[] old_data;
    }

};

#endif //COLLECTIONS_MYHASHMAP_HPP