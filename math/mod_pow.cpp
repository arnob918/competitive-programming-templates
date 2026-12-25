// a^b % m in O(log b), for b >= 0 and 1 <= m <= 10^18. Negative a is allowed.
#include <bits/stdc++.h>
using namespace std;

long long bigmod(long long a, long long b, long long m){
	long long gg = (a%m + m) % m;
	long long ret = 1%m;
	while(b){
		if(b%2) ret = (__int128)ret*gg % m;
		gg = (__int128)gg*gg % m;
		b /= 2;
	}
	return ret;
}
