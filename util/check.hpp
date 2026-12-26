#pragma once
#include <cmath>
#include <cstdlib>
#include <exception>
#include <iostream>

// Three small helpers for the tests.

// CHECK(a == b) stops the program and names the line if it isn't true.
#define CHECK(...)                                                     \
    do {                                                               \
        if (!(__VA_ARGS__)) {                                          \
            std::cerr << __FILE__ << ":" << __LINE__ << ": failed: "   \
                      << #__VA_ARGS__ << "\n";                         \
            std::exit(1);                                              \
        }                                                              \
    } while (0)

// Are two numbers equal, give or take rounding?
inline bool near(double a, double b, double tolerance = 1e-4) {
    return std::abs(a - b) <= tolerance * (1 + std::abs(b));
}

// Does calling f throw an exception of type E?
template <typename E, typename F>
bool throws(F f) {
    try { f(); } catch (const E&) { return true; }
    return false;
}
