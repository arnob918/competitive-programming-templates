// Compared with sorting each subarray.
#include "../data-structures/persistent_segment_tree.cpp"
#include "test.h"

int main() {
    for (int it = 0; it < 300; it++) {
        n = rnd(1, 25);
        int lim = it % 2 ? 5 : 1000000000;
        for (int i = 1; i <= n; i++) a[i] = rnd(-lim, lim);
        persistentsegtree();
        for (int l = 1; l <= n; l++)
            for (int r = l; r <= n; r++) {
                vector<int> v(a + l, a + r + 1);
                sort(v.begin(), v.end());
                for (int k = 1; k <= (int)v.size(); k++) CHECK(kth_smallest(l, r, k) == v[k - 1]);
            }
    }
    // Largest size: the arrays must be big enough.
    n = mxn - 1;
    for (int i = 1; i <= n; i++) a[i] = n - i;
    persistentsegtree();
    for (int k = 1; k <= n; k += 97) CHECK(kth_smallest(1, n, k) == k - 1);
}
