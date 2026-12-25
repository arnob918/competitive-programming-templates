// A set that also finds an element's rank and the k-th element, in O(log n).
// GCC only.
//   s.order_of_key(x)   how many elements come before x
//   s.find_by_order(k)  iterator to the k-th element, counting from 0
// With greater<T> the order is reversed, so order_of_key counts larger elements.
// For repeated values, store pair<value, unique id>.
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template <typename T, typename Compare = less<T>>
using o_set = tree<T, null_type, Compare, rb_tree_tag, tree_order_statistics_node_update>;
