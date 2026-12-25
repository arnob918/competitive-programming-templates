// Compared with repeated multiplication, and Fermat's little theorem for a large prime.
#include "../math/mod_pow.cpp"
#include "test.h"

int main() {
    for (int it = 0; it < 20000; it++) {
        long long m = it % 2 ? rnd(1, 50) : rnd(1, 1000000000000000000LL);
        long long a = rnd(-1000000000000000000LL, 1000000000000000000LL);
        int b = rnd(0, 40);
        __int128 want = 1 % m;
        for (int i = 0; i < b; i++) want = want * ((a % m + m) % m) % m;
        CHECK(bigmod(a, b, m) == (long long)want);
    }
    const long long p = 999999999999999989LL; // prime
    for (int it = 0; it < 100; it++) CHECK(bigmod(rnd(1, p - 1), p - 1, p) == 1);
}
