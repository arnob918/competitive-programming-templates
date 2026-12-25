// Visit only the set bits of a bitset, in O(B / 64 + number of set bits).
// GCC only. _Find_first() and _Find_next(i) return B when there is no such bit.
#include <bits/stdc++.h>
using namespace std;

template <size_t B>
vector<int> set_bits(const bitset<B> &bs){
	vector<int> res;
	for(size_t i = bs._Find_first(); i < B; i = bs._Find_next(i)){
		res.push_back(i);
	}
	return res;
}
