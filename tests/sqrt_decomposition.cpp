// Compared with a plain array.
#include "../data-structures/sqrt_decomposition.cpp"
#include "test.h"

int main() {
    for (int n : {1, 319, 320, 321, 640, 2000}) {
        vector<ll> v(n);
        for (auto &x : v) x = rnd(-1000000000, 1000000000);
        sqrtDecomposition s;
        s.init(v);
        for (int it = 0; it < 3000; it++) {
            int l = rnd(1, n), r = rnd(1, n);
            if (l > r) swap(l, r);
            if (rnd(0, 1)) {
                ll x = rnd(-1000000000, 1000000000);
                s.update(l, r, x);
                for (int i = l; i <= r; i++) v[i - 1] += x;
            }
            else CHECK(s.query(l, r) == accumulate(v.begin() + l - 1, v.begin() + r, 0LL));
        }
    }
}
