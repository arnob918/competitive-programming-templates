// Compared with a sorted vector, in both orders.
#include "../data-structures/ordered_set.cpp"
#include "test.h"

template <typename Compare>
void check() {
    o_set<int, Compare> s;
    vector<int> v;
    Compare before;
    for (int it = 0; it < 3000; it++) {
        int x = rnd(0, 200);
        auto at = lower_bound(v.begin(), v.end(), x, before);
        bool has = at != v.end() && *at == x;
        CHECK((int)s.order_of_key(x) == at - v.begin());
        if (has) s.erase(x), v.erase(at);
        else s.insert(x), v.insert(at, x);
        int k = rnd(0, v.size());
        if (k == (int)v.size()) CHECK(s.find_by_order(k) == s.end());
        else CHECK(*s.find_by_order(k) == v[k]);
    }
}

int main() {
    check<less<int>>();
    check<greater<int>>();
}
