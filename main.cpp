#include <iostream>
#include <concepts>
#include <iterator>
#include <vector>
using namespace std;


template <typename C>
concept Iterable = requires (C c){
    begin(c);
    end(c);
};

template <typename T>
concept Addable = requires (T a, T b){
    {a + b } -> same_as<T>;
    {a - b} -> same_as<T>;
};

template <typename T>
concept Divisible = requires (T a, size_t n){
    {a/n} -> same_as<T>;
};


template <typename T>
concept Comparable = requires (T a, T b){
    {a<b} -> convertible_to<bool>;
} && !same_as<T, string>;


namespace core_numeric {

    template<Iterable C>
    requires Addable<typename C::value_type>
    auto sum(const C& container) {
        using T = typename C::value_type;
        T result = {};
        for (const auto& value : container) {
            result = result + value;
        }
        return result;
    }


    template<Iterable C>
    requires Addable<typename C::value_type> && Divisible<typename C::value_type>
    auto mean(const C& container) {
        using T= typename C::value_type;
        size_t n = distance(begin(container), end(container));
        if (n == 0) return T{};
        T s = sum(container);
        return s / n;
    }


    template <Iterable C>
    requires Addable<typename C::value_type> && Divisible<typename C::value_type>
    auto variance(const C& container) {
        using T = typename C::value_type;
        auto m = mean(container);
        T acc = {};
        for (const auto& x : container) {
            T diff =x-m;
            acc =acc +(diff * diff);
        }
        return acc/size(container);
    }


    template<Iterable C>
    requires Comparable<typename C::value_type>
    auto max (const C& container) {
        if (empty(container)) {
            throw runtime_error("Contenedr vacio");
        }
        auto it = begin(container);
        auto result = *it;
        ++it;

        for (; it != end(container); ++it) {
            if (result < *it) {
                result = *it;
            }
        }
        return result;
    }


    template <Iterable C, typename Func>
    auto transform_reduce(const C& container, Func F) {
        auto it = begin(container);
        auto result = F(*it);
        for (++it; it!= end(container); ++it) {
            result = result + F(*it);
        }
        return result;
    }


    template<Addable T, Addable... Ts>
    requires (same_as<T, Ts> && ...)
    auto sum_variadic(T primero, Ts... resto) {
        return (primero + ... + resto);
    }

    template<Addable T, Addable... Ts>
    requires Divisible<T> && (same_as<T, Ts> && ...)
    auto mean_variadic(T primero, Ts... resto) {
        auto s= (primero + ... + resto);
        size_t n = 1 + sizeof...(resto);
        return s / n;
    }

    template<Addable T, Addable... Ts>
        requires Divisible<T> && (same_as<T, Ts> && ...)
        auto variance_variadic(T primero, Ts... resto){
        size_t n = 1 + sizeof...(resto);
        T s = (primero + ... + resto);
        T m = s / n;
        T valores[] = {primero, resto...};
        T accum = {};

        for (size_t i = 0; i < n; ++i) {
            T diff = valores[i] - m;
            accum = accum + (diff * diff);
        }

        if constexpr (is_integral_v<T>) {
            return static_cast<double>(accum)/n;
        } else {
            return accum/n;
        }
    }
}