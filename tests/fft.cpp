// Compared with direct multiplication.
#include "../math/fft.cpp"
#include "test.h"

vector<long long> slow(const vector<long long> &a, const vector<long long> &b) {
    vector<long long> r(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++) r[i + j] += a[i] * b[j];
    return r;
}

int main() {
    for (int it = 0; it < 300; it++) {
        long long big = it % 2 ? 9 : 100000;
        vector<long long> a(rnd(1, 80)), b(rnd(1, 80));
        for (auto &x : a) x = rnd(-big, big);
        for (auto &x : b) x = rnd(-big, big);
        CHECK(multiply(a, b) == slow(a, b));
    }
    vector<long long> a(4000), b(3000);
    for (auto &x : a) x = rnd(0, 1000);
    for (auto &x : b) x = rnd(0, 1000);
    CHECK(multiply(a, b) == slow(a, b));
    CHECK(multiply({}, a).empty());

    // All coefficients equal, so the answer is known without the slow method.
    int n = 100000;
    auto r = multiply(vector<long long>(n, 1000), vector<long long>(n, 1000));
    for (int i = 0; i < 2 * n - 1; i++) CHECK(r[i] == 1000000LL * min(i + 1, 2 * n - 1 - i));

    for (int it = 0; it < 100; it++) {
        vector<long long> have(rnd(1, 8));
        for (auto &x : have) x = rnd(0, 1);
        int k = rnd(0, 9);
        set<int> sums = {0};
        for (int step = 0; step < k; step++) {
            set<int> next;
            for (int s : sums)
                for (int i = 0; i < (int)have.size(); i++)
                    if (have[i]) next.insert(s + i);
            sums = next;
        }
        auto res = k_item_sums(have, k);
        for (int s = 0; s < 100; s++) CHECK((s < (int)res.size() && res[s]) == (sums.count(s) > 0));
    }
}
