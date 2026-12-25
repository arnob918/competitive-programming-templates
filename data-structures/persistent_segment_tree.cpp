// Persistent segment tree. This example finds the k-th smallest value in any
// subarray. Build O(n log n), query O(log n).
// Usage: set n and a[1..n], call persistentsegtree(), then
// kth_smallest(l, r, k) with 1 <= k <= r-l+1.
#include <bits/stdc++.h>
using namespace std;

const int mxn = 1e5+5; //CHECK here for every problem
int root[mxn], leftchild[25*mxn], rightchild[25*mxn], value[25*mxn], a[mxn];
int now = 0, n;
vector<int> sorted_values;

int build(int L, int R){
	int node = ++now;
	value[node] = 0;
	if(L == R) return node;
	int mid = (L+R)>>1;
	leftchild[node] = build(L, mid);
	rightchild[node] = build(mid+1, R);
	return node;
}

// Copies the path to position val and adds one there.
int update(int nownode, int L, int R, int val){
	int node = ++now;
	value[node] = value[nownode]+1;
	if(L == R) return node;
	int mid = (L+R)>>1;
	leftchild[node] = leftchild[nownode];
	rightchild[node] = rightchild[nownode];
	if(val <= mid){
		leftchild[node] = update(leftchild[nownode], L, mid, val);
	}
	else{
		rightchild[node] = update(rightchild[nownode], mid+1, R, val);
	}
	return node;
}

// Counts between two versions are the difference between their values.
int query(int leftnode, int rightnode, int L, int R, int k){
	if(L == R) return L;
	int leftcnt = value[leftchild[rightnode]]-value[leftchild[leftnode]];
	int mid = (L+R)>>1;
	if(leftcnt >= k){
		return query(leftchild[leftnode], leftchild[rightnode], L, mid, k);
	}
	else{
		return query(rightchild[leftnode], rightchild[rightnode], mid+1, R, k-leftcnt);
	}
}

void persistentsegtree(){
	now = 0;
	sorted_values.assign(a+1, a+n+1);
	sort(sorted_values.begin(), sorted_values.end());
	sorted_values.erase(unique(sorted_values.begin(), sorted_values.end()), sorted_values.end());
	int m = sorted_values.size();
	root[0] = build(0, m-1);
	for(int i=1; i<=n; i++){
		int at = lower_bound(sorted_values.begin(), sorted_values.end(), a[i])-sorted_values.begin();
		root[i] = update(root[i-1], 0, m-1, at);
	}
}

int kth_smallest(int l, int r, int k){
	return sorted_values[query(root[l-1], root[r], 0, (int)sorted_values.size()-1, k)];
}
