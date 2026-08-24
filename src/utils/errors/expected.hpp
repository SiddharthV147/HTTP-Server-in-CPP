#ifndef EXPECTED_HPP
#define EXPECTED_HPP
#include <variant>

#include "error.hpp"

template<typename T, typename  E>
class expected {

private:
    std::variant<T, E> data;

public:
    constexpr expected(T val) : data{val} {}
    constexpr expected(E e) : data{e} {}

    constexpr bool has_value() const noexcept {
        return std::holds_alternative<T>(data);
    }

    constexpr const T& value() const noexcept {
        return std::get<T>(data);
    }

    constexpr const E& error() const noexcept {
        return std::get<E>(data);
    }
};


#endif // EXPECTED_HPP
