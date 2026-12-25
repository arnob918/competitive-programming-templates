// Max flow must equal the smallest cut, found by trying every cut.
#include "../graph/dinic.cpp"
#include "test.h"

int main() {
    for (int it = 0; it < 3000; it++) {
        int n = it % 3 == 0 ? 8 : rnd(2, 8), m = rnd(0, 20);
        vector<vector<long long>> cap(n, vector<long long>(n));
        Dinic d(n);
        auto add = [&](int u, int v, int c) {
            if (u != v) cap[u][v] += c;
            d.addEdge(u, v, c);
        };
        if (it % 3 == 0) {
            // The shortest path 0-1-2-7 is used first, and part of 1-2 must be
            // undone later. Random graphs rarely need that.
            for (auto [u, v] : vector<pair<int, int>>{{0, 1}, {1, 2}, {2, 7}, {0, 3}, {3, 4}, {4, 2}, {1, 5}, {5, 6}, {6, 7}})
                add(u, v, rnd(1, 5));
            m = rnd(0, 3);
        }
        while (m--) add(rnd(0, n - 1), rnd(0, n - 1), rnd(0, it % 3 == 1 ? 1000000000 : 5));
        long long best = LLONG_MAX;
        for (int mask = 0; mask < 1 << n; mask++) {
            if (!(mask & 1) || mask >> (n - 1) & 1) continue;
            long long cut = 0;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if ((mask >> i & 1) && !(mask >> j & 1)) cut += cap[i][j];
            best = min(best, cut);
        }
        CHECK(d.maxFlow(0, n - 1) == best);
    }
}
