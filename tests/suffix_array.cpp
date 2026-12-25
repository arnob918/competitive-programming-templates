// Compared with sorting the suffixes directly.
#include "../strings/suffix_array.cpp"
#include "test.h"

void check(const string &s) {
    build_suffix_array(s);
    vector<string> suf;
    for (int i = 0; i <= (int)s.size(); i++) suf.push_back(s.substr(i));
    sort(suf.begin(), suf.end());
    CHECK(n == (int)suf.size());
    auto common = [](const string &x, const string &y) {
        int k = 0;
        while (k < (int)min(x.size(), y.size()) && x[k] == y[k]) k++;
        return k;
    };
    for (int i = 0; i < n; i++) {
        CHECK(s.substr(p[i]) == suf[i]);
        CHECK(c[p[i]] == i);
        if (i) CHECK(lc[i] == common(suf[i - 1], suf[i]));
        for (int j = 0; j < n; j++) CHECK(lcp_of_ranks(i, j) == common(suf[i], suf[j]));
    }
}

int main() {
    for (string s : {"", "a", "banana", "aaaaaaaa", "a b!a b#"}) check(s);
    for (int it = 0; it < 500; it++) {
        int len = rnd(1, 40), letters = rnd(1, 4);
        string s;
        while (len--) s += char(it % 2 ? 'a' + rnd(0, letters) : rnd(' ', '~'));
        check(s);
    }
    // Largest supported size, checked with the known answer for a repeated letter.
    build_suffix_array(string(N - 2, 'a'));
    for (int i = 1; i < n; i++) CHECK(p[i] == n - 1 - i && lc[i] == i - 1);
}
