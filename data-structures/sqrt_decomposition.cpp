// Sqrt decomposition with lazy blocks. This example supports adding to a range
// and summing a range, each in O(sqrt n).
// Usage: sqrtDecomposition s; s.init(values); positions are 1..n.
// For another problem, change semiupdate, fullupdate, semiquery and fullquery.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct sqrtDecomposition
{
	static const int sz = 320; // about sqrt(n)

	struct node
	{
		int L, R;
		ll sum = 0;     // total of the block, including lazyval
		ll lazyval = 0; // added to every element, not yet written to val
	};

	vector<ll> val;
	vector<node> blocks;

	void pushdown(node &b){
		if(b.lazyval == 0) return;
		for(int i=b.L; i<=b.R; i++) val[i] += b.lazyval;
		b.lazyval = 0;
	}

	void semiupdate(node &b, int l, int r, ll x){
		pushdown(b);
		for(int i=l; i<=r; i++) val[i] += x;
		b.sum += x*(r-l+1);
	}

	void fullupdate(node &b, ll x){
		b.lazyval += x;
		b.sum += x*(b.R-b.L+1);
	}

	ll semiquery(node &b, int l, int r){
		pushdown(b);
		ll ret = 0;
		for(int i=l; i<=r; i++) ret += val[i];
		return ret;
	}

	ll fullquery(node &b){
		return b.sum;
	}

	void init(const vector<ll> &values){
		int n = values.size();
		val.assign(n+1, 0);
		blocks.assign((n+sz-1)/sz, node());
		for(int i=0; i<(int)blocks.size(); i++){
			blocks[i].L = i*sz+1;
			blocks[i].R = min(n, (i+1)*sz);
		}
		for(int i=1; i<=n; i++){
			val[i] = values[i-1];
			blocks[(i-1)/sz].sum += val[i];
		}
	}

	void update(int l, int r, ll x){
		for(int i=(l-1)/sz; i<=(r-1)/sz; i++){
			node &b = blocks[i];
			if(l<=b.L && r>=b.R) fullupdate(b, x);
			else semiupdate(b, max(l, b.L), min(r, b.R), x);
		}
	}

	ll query(int l, int r){
		ll ret = 0;
		for(int i=(l-1)/sz; i<=(r-1)/sz; i++){
			node &b = blocks[i];
			if(l<=b.L && r>=b.R) ret += fullquery(b);
			else ret += semiquery(b, max(l, b.L), min(r, b.R));
		}
		return ret;
	}
};
