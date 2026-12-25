// The centroid tree must be shallow, and u, v must have a common ancestor in it
// that lies on the path u-v of the original tree.
#include "../graph/centroid_decomposition.cpp"
#include "test.h"

int main() {
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 50);
        vector<vector<int>> dist(n + 1, vector<int>(n + 1, 1000));
        for (int i = 1; i <= n; i++) {
            Graph[i].clear(), composedtree[i].clear();
            vis[i] = false, dist[i][i] = 0;
        }
        root = -1;
        int back = it % 3 == 0 ? 1 : n;
        for (int i = 2; i <= n; i++) {
            int up = rnd(max(1, i - back), i - 1);
            Graph[i].push_back(up), Graph[up].push_back(i);
            dist[i][up] = dist[up][i] = 1;
        }
        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

        Decomposition(1, 0);
        CHECK(Par[root] == -1);
        for (int u = 1; u <= n; u++) {
            CHECK(vis[u] && (1 << depth[u]) <= n);
            if (u != root) CHECK(depth[u] == depth[Par[u]] + 1);
            for (int v = 1; v <= n; v++) {
                int x = u, y = v;
                while (x != y) {
                    if (depth[x] >= depth[y]) x = Par[x];
                    else y = Par[y];
                }
                CHECK(dist[u][x] + dist[x][v] == dist[u][v]);
            }
        }
    }
}
