// Compared with collecting the colours of each subtree in a set.
#include "../graph/dsu_on_tree.cpp"
#include "test.h"

int main() {
    for (int it = 0; it < 500; it++) {
        n = rnd(1, 60);
        fill(cnt, cnt + mxn, 0);
        distinct_colors = 0;
        int colours = rnd(1, 20), back = it % 3 == 0 ? 1 : n;
        vector<int> up(n + 1);
        for (int i = 1; i <= n; i++) adj[i].clear(), color[i] = rnd(0, colours);
        for (int i = 2; i <= n; i++) {
            up[i] = rnd(max(1, i - back), i - 1);
            adj[i].push_back(up[i]), adj[up[i]].push_back(i);
        }
        call(1);
        dfs(1);
        vector<set<int>> seen(n + 1);
        for (int i = n; i >= 1; i--) { // parents have smaller numbers
            seen[i].insert(color[i]);
            CHECK(answer[i] == (int)seen[i].size());
            seen[up[i]].insert(seen[i].begin(), seen[i].end());
        }
    }
}
