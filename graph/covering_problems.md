# Covering problems and matching

`M` is the size of the maximum matching and `V` is the number of nodes.

| Problem | Graph | Answer |
|---|---|---|
| **Maximum independent set**: most nodes with no edge between them | Bipartite | `V - M` |
| **Minimum vertex cover**: fewest nodes that touch every edge | Bipartite | `M` |
| **Minimum edge cover**: fewest edges that touch every node | Any graph without isolated nodes | `V - M` |
| **Minimum path cover, vertex-disjoint**: fewest paths that visit every node once | DAG | `V - M` on the split graph |
| **Minimum path cover, paths may share nodes** | Any directed graph | See below |

**Split graph:** make two copies of every node, "from" on the left and "to" on
the right. For each edge `u -> v`, connect "from `u`" to "to `v`".

**Paths that may share nodes:**
1. Compress each strongly connected component into one node, which gives a DAG.
2. Take the transitive closure: add `u -> v` whenever `v` can be reached from `u`.
3. Solve the vertex-disjoint version on the result.
