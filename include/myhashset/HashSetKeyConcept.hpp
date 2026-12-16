#ifndef COLLECTIONS_HASHSETKEYCONCEPT_HPP
#define COLLECTIONS_HASHSETKEYCONCEPT_HPP

#include <concepts>
#include <cstddef>
#include <functional>

/**
 * @tparam T Must be equality comparable, default constructible, and hashable.
 *         `std::hash<T>` must return a value convertible to `size_t`.
 */
template <typename T>
concept HashSetKey =
    std::equality_comparable<T>
    && std::default_initializable<T>
    && requires(T value) { { std::hash<T>{}(value) } -> std::convertible_to<size_t>; };

#endif //COLLECTIONS_HASHSETKEYCONCEPT_HPP