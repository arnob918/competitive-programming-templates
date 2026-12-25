// Shared by all tests. The seed is fixed, so a failure can be repeated.
#pragma once
#include <bits/stdc++.h>

inline std::mt19937_64 rng(20240918);

// Random whole number in [l, r].
inline long long rnd(long long l, long long r) {
    return std::uniform_int_distribution<long long>(l, r)(rng);
}

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << __FILE__ << ":" << __LINE__ << ": " #cond "\n";     \
            std::exit(1);                                                    \
        }                                                                    \
    } while (0)
