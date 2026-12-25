# Competitive programming templates

[![Tests](https://github.com/arnob918/competitive-programming-templates/actions/workflows/tests.yml/badge.svg)](https://github.com/arnob918/competitive-programming-templates/actions/workflows/tests.yml)

C++17 templates I collected and used while competing. Each file compiles on its
own, and each has a randomised test that runs on every push.

I'm Arnob Sarker, an ICPC World Finalist (2024) and
[Codeforces](https://codeforces.com/profile/Arnob) Master (max rating 2151).

## Templates

| Template | What it does | Complexity | Tested against |
|---|---|---|---|
| **Graphs** | | | |
| [Dinic](graph/dinic.cpp) | Maximum flow | O(V²E) | Every possible cut |
| [LCA](graph/lca.cpp) | Lowest common ancestor, binary lifting | O(n log n) build, O(log n) query | Walking up the tree |
| [Centroid decomposition](graph/centroid_decomposition.cpp) | Centroid tree for path problems | O(n log n) | All-pairs distances |
| [DSU on tree](graph/dsu_on_tree.cpp) | Distinct colours in every subtree | O(n log n) | A set per subtree |
| **Strings** | | | |
| [Suffix array](strings/suffix_array.cpp) | Suffix array, LCP array, LCP of any two suffixes | O(n log n) build, O(1) query | Sorting the suffixes |
| **Math** | | | |
| [Big integer](math/bigint.cpp) | Signed arithmetic of any size | Karatsuba multiplication | `__int128` and identities |
| [FFT](math/fft.cpp) | Polynomial multiplication | O(n log n) | Direct multiplication |
| [Matrix](math/matrix.cpp) | Modular matrix operations and power | O(n³ log b) power | Repeated multiplication |
| [Modular power](math/mod_pow.cpp) | a^b mod m, for m up to 10^18 | O(log b) | Repeated multiplication |
| [Phi sieve](math/phi_sieve.cpp) | Euler's phi up to 2,000,000 | O(n log log n) | Counting coprimes, factorisation |
| **Geometry** | | | |
| [Integer geometry](geometry/integer_geometry.cpp) | Products, segment intersection, convex hull | O(n log n) hull | Exact 128-bit checks |
| [Line intersection](geometry/line_intersection.cpp) | Where lines and segments meet | O(1) | Exact integer checks |
| **Data structures** | | | |
| [Persistent segment tree](data-structures/persistent_segment_tree.cpp) | k-th smallest in a subarray | O(log n) query | Sorting the subarray |
| [Sqrt decomposition](data-structures/sqrt_decomposition.cpp) | Range add, range sum | O(√n) | A plain array |
| [Ordered set](data-structures/ordered_set.cpp) | Rank and k-th element | O(log n) | A sorted vector |
| [Bitset iteration](data-structures/bitset_iteration.cpp) | Visit only the set bits | O(B/64 + set bits) | Checking every bit |

There are also notes on [covering problems and matching](graph/covering_problems.md),
and a [stress-test script](tools/stress.sh) for comparing a solution with a brute force.

## Using a template

Copy the file into your solution. The comment at the top explains how to call it.
Array sizes are constants near the top, so check them against the problem's limits.

## Running the tests

```bash
./run_tests.sh
```

This needs Linux and a recent GCC. The tests run with address and
undefined-behaviour checks on, so overflow and out-of-range access also fail.

## Credits

Some of this code comes from others:

- **FFT and convex hull:** adapted from [cp-algorithms](https://cp-algorithms.com), licensed under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
- **Big integer:** a template widely shared on Codeforces, with additions by Arpa.
- **Line intersection:** return values follow [KACTL](https://github.com/kth-competitive-programming/kactl).
- **Integer segment intersection:** follows the version on [GeeksforGeeks](https://www.geeksforgeeks.org/check-if-two-given-line-segments-intersect/).

If I've missed a credit, please open an issue.
