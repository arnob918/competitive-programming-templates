// Compared with walking up from both nodes.
#include "../graph/lca.cpp"
#include "test.h"

int main() {
    for (int it = 0; it < 200; it++) {
        n = rnd(1, 60);
        for (int i = 1; i <= n; i++) adj[i].clear();
        int back = it % 3 == 0 ? 1 : n; // every third tree is a path
        for (int i = 2; i <= n; i++) {
            int up = rnd(max(1, i - back), i - 1);
            adj[i].push_back(up), adj[up].push_back(i);
        }
        build_lca();
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++) {
                int x = u, y = v;
                while (x != y) (dis[x] > dis[y] ? x : y) = par[dis[x] > dis[y] ? x : y];
                CHECK(lca(u, v) == x);
            }
    }
}
