// Compared with repeated multiplication and direct sums.
#include "../math/matrix.cpp"
#include "test.h"

mat<long long> random_matrix(int r, int c) {
    mat<long long> m(r, c);
    for (auto &row : m.m)
        for (auto &x : row) x = rnd(0, mod - 1);
    return m;
}

int main() {
    for (int it = 0; it < 300; it++) {
        int r = rnd(1, 5), k = rnd(1, 5), c = rnd(1, 5);
        auto a = random_matrix(r, k), a2 = random_matrix(r, k), b = random_matrix(k, c);
        auto prod = a * b, sum = a + a2, diff = a - a2;
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                __int128 all = 0;
                for (int t = 0; t < k; t++) all += (__int128)a.m[i][t] * b.m[t][j];
                CHECK(prod.m[i][j] == (long long)(all % mod));
            }
            for (int j = 0; j < k; j++) {
                CHECK(sum.m[i][j] == (a.m[i][j] + a2.m[i][j]) % mod);
                CHECK(diff.m[i][j] == ((a.m[i][j] - a2.m[i][j]) % mod + mod) % mod);
            }
        }
        auto base = random_matrix(r, r);
        mat<long long> want(r, r);
        want.makeidentity();
        int e = rnd(0, 20);
        for (int i = 0; i < e; i++) want = want * base;
        CHECK((base ^ e).m == want.m);
    }
}
