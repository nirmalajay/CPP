#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cstddef>
#include <iostream>
#include <string>
#include <numeric>
#include <stdexcept>
#include <type_traits>

using std::size_t;

template <std::size_t N, typename value_t = double>
requires (N > 0) && std::is_arithmetic_v<value_t>
class Vector {
    value_t data[N];

public:

    // declaring iterators for the vector class
    using iterator = value_t*;
    using const_iterator = const value_t*;

    Vector() : data{} {}

    explicit Vector(value_t initValue) {
        for (size_t i = 0; i < N; ++i) data[i] = initValue;
    }

    explicit Vector(const value_t* buffer) {
        for (size_t i = 0; i < N; ++i) data[i] = buffer[i];
    }

    // rule of 5: a plain array member needs no custom handling, so the defaults are right
    Vector(const Vector&) = default;
    Vector(Vector&&) noexcept = default;
    Vector& operator=(const Vector&) = default;
    Vector& operator=(Vector&&) noexcept = default;
    ~Vector() = default;


    //operator[] and size functions
    value_t& operator[](size_t i) { return data[i]; }
    const value_t& operator[](size_t i) const { return data[i]; }

    constexpr size_t size() const noexcept { return N; }

    iterator begin() noexcept { return data; }
    iterator end() noexcept { return data + N; }
    const_iterator begin() const noexcept { return data; }
    const_iterator end() const noexcept { return data + N; }

    // comparison operators
    bool operator==(const Vector& other) const {
        for (size_t i = 0; i < N; ++i)
            if (data[i] != other.data[i]) return false;
        return true;
    }
    bool operator!=(const Vector& other) const { return !(*this == other); }

    // Operands are taken as const Vector& (same N and value_t), so the compiler rejects mismatched sizes
    // addition assignment operator
    Vector& operator+=(const Vector& other) {
        for (size_t i = 0; i < N; ++i) data[i] += other.data[i];
        return *this;
    }

    // simple addition operator
    Vector operator+(const Vector& other) const {
        Vector result(*this);
        result += other;
        return result;
    }

    // subtraction assignment operator
    Vector& operator-=(const Vector& other) {
        for (size_t i = 0; i < N; ++i) data[i] -= other.data[i];
        return *this;
    }
    // simple subtraction operator
    Vector operator-(const Vector& other) const {
        Vector result(*this);
        result -= other;
        return result;
    }

    // multiplication assignment operator
    Vector& operator*=(const Vector& other) {
        for (size_t i = 0; i < N; ++i) data[i] *= other.data[i];
        return *this;
    }
    // simple multiplication operator
    Vector operator*(const Vector& other) const {
        Vector result(*this);
        result *= other;
        return result;
    }


    // dot product function using accumulate
    value_t dot(const Vector& other) const {
        size_t i = 0;
        return std::accumulate(begin(), end(), value_t{},
                               [&](value_t sum, value_t x) { return sum + x * other[i++]; });
    }
};


// print operator (ostream) for Vector
template <size_t N, typename value_t = double>
std::ostream& operator<<(std::ostream& out, const Vector<N, value_t>& v) {
    for (size_t i = 0; i < N; ++i) {
        if (i > 0) out << ' ';
        out << v[i];
    }
    return out;
}


// input operator (istream) for Vector
template <size_t N, typename value_t = double>
std::istream& operator>>(std::istream& in, Vector<N, value_t>& v) {
    Vector<N, value_t> tmp;
    for (size_t i = 0; i < N; ++i) {
        if (!(in >> tmp[i]))
            throw std::runtime_error("Vector: could not read element " + std::to_string(i));
    }
    v = tmp;
    return in;
}

#endif
// Since the above Vector class stores plain arrays, it does not manage dynamic memory, so it is a clean report without any memory leaks.
