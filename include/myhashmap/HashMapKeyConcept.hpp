#ifndef COLLECTIONS_HASHMAPKEYCONCEPT_HPP
#define COLLECTIONS_HASHMAPKEYCONCEPT_HPP

#include <concepts>
#include <functional>
#include <cstddef>

/**
 * @tparam T Must be equality comparable, default constructible, and hashable.
 *         `std::hash<T>` must return a value convertible to `size_t`.
 */
template <typename T>
concept HashMapKey =
    std::equality_comparable<T>
    && std::default_initializable<T>
    && requires(T value) { { std::hash<T>{}(value) } -> std::convertible_to<size_t>; };

/**
 * @tparam F Must be default constructible.
 */
template <typename F>
concept HashMapValue = std::default_initializable<F>;

#endif //COLLECTIONS_HASHMAPKEYCONCEPT_HPP