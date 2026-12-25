// Compared with counting coprime numbers, and with factorisation for large x.
#include "../math/phi_sieve.cpp"
#include "test.h"

int main() {
    sievePHI();
    for (int x = 1; x <= 1500; x++) {
        int want = 0;
        for (int y = 1; y <= x; y++) want += __gcd(x, y) == 1;
        CHECK(phi[x] == want);
    }
    for (int it = 0; it < 20000; it++) {
        int x = it ? rnd(1, MAX - 1) : MAX - 1, left = x, want = x;
        for (int q = 2; q * q <= left; q++) {
            if (left % q) continue;
            want = want / q * (q - 1);
            while (left % q == 0) left /= q;
        }
        if (left > 1) want = want / left * (left - 1);
        CHECK(phi[x] == want);
    }
}
