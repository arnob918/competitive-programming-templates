// Centroid decomposition. O(n log n); the centroid tree has depth O(log n).
// Every path u-v passes through the lowest common ancestor of u and v in the
// centroid tree, so path queries only need to look at the ancestors.
// Usage: fill Graph (undirected tree), call Decomposition(1, 0).
#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
int NodesCount, root=-1; // root of the centroid tree
int SubTreeNodeCount[N];
int Par[N]; // parent in the centroid tree, -1 for the root
vector<int> Graph[N], composedtree[N];
int depth[N];
bool vis[N];

void DepthFirstSearch(int Child, int Parent){
	NodesCount++;
	SubTreeNodeCount[Child] = 1;
	for(auto NewChild: Graph[Child]){
		if(NewChild == Parent || vis[NewChild] == 1) continue;
		DepthFirstSearch(NewChild, Child);
		SubTreeNodeCount[Child] += SubTreeNodeCount[NewChild];
	}
}

int GetCentroidNode(int Child, int Parent){
	for(auto NewChild: Graph[Child]){
		if(NewChild == Parent || vis[NewChild] == 1) continue;
		if(SubTreeNodeCount[NewChild] > (NodesCount>>1)) return GetCentroidNode(NewChild, Child);
	}
	return Child;
}

void Decomposition(int child, int Depth, int parent=-1){
	NodesCount = 0;
	DepthFirstSearch(child, child);
	int CentroidNode = GetCentroidNode(child, child);
	depth[CentroidNode] = Depth;
	Par[CentroidNode] = parent;
	if(root == -1) root = CentroidNode;
	if(parent != -1){
		composedtree[CentroidNode].push_back(parent);
		composedtree[parent].push_back(CentroidNode);
	}
	vis[CentroidNode] = 1;
	for(auto newchild: Graph[CentroidNode]){
		if(newchild == parent || vis[newchild] == 1) continue;
		Decomposition(newchild, Depth+1, CentroidNode);
	}
}
