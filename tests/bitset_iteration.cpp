// Compared with looking at every bit.
#include "../data-structures/bitset_iteration.cpp"
#include "test.h"

template <size_t B>
void check() {
    for (int it = 0; it < 500; it++) {
        bitset<B> bs;
        for (int k = rnd(0, 20); k--;) bs[rnd(0, B - 1)] = 1;
        if (it == 0) bs.set();
        vector<int> want;
        for (size_t i = 0; i < B; i++) if (bs[i]) want.push_back(i);
        CHECK(set_bits(bs) == want);
    }
}

int main() {
    check<1>();
    check<17>();
    check<64>();
    check<1000>();
}
