// Euler's phi for every number up to MAX - 1. O(MAX log log MAX).
// phi[x] is how many numbers in 1..x share no common factor with x.
#include <bits/stdc++.h>
using namespace std;

const int MAX = 2000100;
int phi[MAX];

void sievePHI(){
	phi[1] = 1;
	for(int i=2; i<MAX; i++){
		if(phi[i] != 0) continue; // not a prime
		phi[i] = i-1;
		for(long long j=2LL*i; j<MAX; j+=i){
			if(phi[j] == 0) phi[j] = j;
			phi[j] = phi[j]/i*(i-1);
		}
	}
}
