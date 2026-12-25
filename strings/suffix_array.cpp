// Suffix array with radix sort, LCP array and LCP of any two suffixes.
// Build O(n log n), lcp_of_ranks O(1).
// Usage: build_suffix_array(s). Works for ASCII text without '\0'.
//   n      length of s plus 1, because a '\0' end marker is added
//   p[i]   start of the i-th smallest suffix; p[0] is the end marker
//   c[i]   rank of the suffix that starts at i
//   lc[i]  common prefix length of suffixes p[i-1] and p[i], for i >= 1
#include <bits/stdc++.h>
using namespace std;

const int N = 200005; // max length + 2
const int LG = 18;    // 2^LG must be greater than N
string str;
int n;
int p[N], c[N], lc[N];
int tb[LG][N];
pair<char, int> order[N];
pair<pair<int, int>, int> a[N];
pair<pair<int, int>, int> tmp[N];
int cnt[N], pos[N];

void suff_array(){
	for(int i=0; i<n; i++){
		order[i] = {str[i], i};
	}
	sort(order, order+n);
	for(int i=0; i<n; i++) p[i] = order[i].second;
	c[p[0]] = 0;
	for(int i=1; i<n; i++){
		c[p[i]] = c[p[i-1]] + (order[i].first != order[i-1].first);
	}
	for(int k=0; (1<<k) < n; k++){
		for(int i=0; i<n; i++){
			a[i] = {{c[i], c[(i+(1<<k))%n]}, i};
		}
		// radix sort: by the second half, then by the first half
		fill(cnt, cnt+n, 0);
		for(int i=0; i<n; i++) cnt[a[i].first.second]++;
		pos[0] = 0;
		for(int i=1; i<n; i++) pos[i] = pos[i-1]+cnt[i-1];
		for(int i=0; i<n; i++) tmp[pos[a[i].first.second]++] = a[i];

		fill(cnt, cnt+n, 0);
		for(int i=0; i<n; i++) cnt[tmp[i].first.first]++;
		pos[0] = 0;
		for(int i=1; i<n; i++) pos[i] = pos[i-1]+cnt[i-1];
		for(int i=0; i<n; i++) a[pos[tmp[i].first.first]++] = tmp[i];

		for(int i=0; i<n; i++) p[i] = a[i].second;
		c[p[0]] = 0;
		for(int i=1; i<n; i++){
			c[p[i]] = c[p[i-1]] + (a[i].first != a[i-1].first);
		}
	}
}

void LCP(){
	int k = 0;
	lc[0] = 0;
	// Stop before n-1: the end marker has rank 0, so nothing comes before it.
	for(int i=0; i<n-1; i++){
		int pp = c[i];
		int j = p[pp-1];
		while(i+k<n && j+k<n && str[i+k] == str[j+k]) k++;
		lc[pp] = k;
		k = max(0, k-1);
	}
}

void sptb(){
	for(int i=0; i<n; i++) tb[0][i] = lc[i];
	for(int po=0; po+1<LG; po++){
		for(int i=0; i+(2<<po)<=n; i++){
			tb[po+1][i] = min(tb[po][i], tb[po][i+(1<<po)]);
		}
	}
}

void build_suffix_array(const string &s){
	str = s;
	str.push_back('\0');
	n = str.size();
	suff_array();
	LCP();
	sptb();
}

// Common prefix length of the suffixes with ranks u and v.
int lcp_of_ranks(int u, int v){
	if(u == v) return n-1-p[u];
	if(u > v) swap(u, v);
	u++;
	int po = __lg(v-u+1);
	return min(tb[po][u], tb[po][v-(1<<po)+1]);
}
