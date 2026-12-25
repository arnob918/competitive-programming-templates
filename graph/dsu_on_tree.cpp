// DSU on tree (small to large). Answers a question about every subtree in
// O(n log n). This example counts the distinct colours in each subtree; for
// another problem, change add(), remove_node() and the line that sets answer[u].
// Usage: set n, color[1..n] and adj, call call(1), then dfs(1).
#include <bits/stdc++.h>
using namespace std;

const int mxn = 200005;
int n, color[mxn], sz[mxn], answer[mxn];
vector<int> adj[mxn];

// nodes[id[u]] lists the subtree of u. A node shares its big child's list.
vector<int> nodes[mxn];
int id[mxn];

int cnt[mxn], distinct_colors = 0; // colours must be below mxn

void add(int x){
	if(cnt[color[x]]++ == 0) distinct_colors++;
}

void remove_node(int x){
	if(--cnt[color[x]] == 0) distinct_colors--;
}

void call(int u, int p = -1){
	sz[u] = 1;
	for(auto v: adj[u]){
		if(v != p){
			call(v, u);
			sz[u] += sz[v];
		}
	}
}

void dfs(int u, int p = -1, int isb = 1){
	int mx = -1, big = -1;
	for(auto v: adj[u]){
		if(v != p && sz[v] > mx){
			mx = sz[v];
			big = v;
		}
	}
	for(auto v: adj[u]){
		if(v != p && v != big) dfs(v, u, 0);
	}
	if(big != -1){
		dfs(big, u, 1); // keeps its counts
		id[u] = id[big];
	}
	else{
		id[u] = u;
		nodes[u].clear();
	}

	vector<int> &mine = nodes[id[u]];
	mine.push_back(u);
	add(u);
	for(auto v: adj[u]){
		if(v == p || v == big) continue;
		for(auto x: nodes[id[v]]){
			mine.push_back(x);
			add(x);
		}
	}

	answer[u] = distinct_colors;

	if(isb == 0){
		for(auto x: mine) remove_node(x);
	}
}
